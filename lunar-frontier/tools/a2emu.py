#!/usr/bin/env python3
"""Minimal headless Apple IIe emulator for testing LUNAR FRONTIER disks.

Not a general emulator: it models only what the game and its boot loader
touch -- 64K main RAM, the aux text page (80STORE/PAGE2), keyboard, the
Disk II stepper phases, and a handful of monitor/firmware entry points,
which are trapped and emulated in Python.

usage:
  a2emu.py DISK.dsk [--cpu 6502|65C02] [--cols 40|80] [--script FILE]
                    [--keys "..."] [--max-steps N] [--quiet]

Script / --keys syntax: plain characters are typed as-is (uppercased);
tokens in angle brackets are special:
  <ESC> <RET> <LEFT> <RIGHT> <UP> <DOWN> <SPC>
  <DUMP>          print the screen once the program is waiting for a key
  <DUMP label>    same, with a label
  <EXPECT text>   fail unless the screen contains text
  <IDLE n>        let the program idle for n extra keyboard polls
Lines starting with # are comments.
"""
import argparse
import re
import sys

from py65.devices import mpu6502, mpu65c02

PHYS2LOG = [0, 7, 14, 6, 13, 5, 12, 4, 11, 3, 10, 2, 9, 1, 8, 15]
KEYMAP = {"ESC": 0x1B, "RET": 0x0D, "LEFT": 0x08, "RIGHT": 0x15,
          "UP": 0x0B, "DOWN": 0x0A, "SPC": 0x20}
IDLE_POLLS = 40        # empty keyboard polls before the next key is typed


class Machine:
    def __init__(self, disk: bytes, cpu: str, cols: int):
        self.main = bytearray(0x10000)
        self.aux = bytearray(0x10000)
        self.disk = disk
        self.cpu_name = cpu
        self.store80 = False
        self.page2 = False
        self.col80 = False
        self.key = 0
        self.strobe = False
        self.polls = 0
        self.steps = 0
        self.last_poll = 0
        self.halftrack = 0
        self.phases = [False] * 4
        self.events = []          # script queue
        self.failures = []
        self.cols_expected = cols
        self.quiet = False

        mem = self

        class Mem:
            def __getitem__(self, a):
                return mem.read(a)

            def __setitem__(self, a, v):
                mem.write(a, v)

        self.mpu = (mpu65c02.MPU if cpu == "65C02" else mpu6502.MPU)(memory=Mem())
        self.valid = [n != "???" for n, _ in self.mpu.disassemble]

    # ---- memory -------------------------------------------------------
    def text_bank(self, a):
        return self.aux if (self.store80 and self.page2 and 0x400 <= a < 0x800) else self.main

    def read(self, a):
        if a < 0xC000:
            if 0x400 <= a < 0x800:
                return self.text_bank(a)[a]
            return self.main[a]
        if a < 0xC100:
            return self.io(a, None)
        return self.main[a]

    def write(self, a, v):
        v &= 0xFF
        if a < 0xC000:
            if 0x400 <= a < 0x800:
                self.text_bank(a)[a] = v
            else:
                self.main[a] = v
        elif a < 0xC100:
            self.io(a, v)
        # ROM area writes are ignored

    def io(self, a, v):
        lo = a & 0xFF
        if lo == 0x00:
            if v is not None:
                self.store80 = False
                return 0
            return self.kbd()
        if lo == 0x01 and v is not None:
            self.store80 = True
            return 0
        if lo == 0x0C and v is not None:
            self.col80 = False
        if lo == 0x0D and v is not None:
            self.col80 = True
        if lo == 0x10:
            self.strobe = False
            return self.key & 0x7F
        if lo == 0x18:
            return 0x80 if self.store80 else 0
        if lo == 0x1F:
            return 0x80 if self.col80 else 0
        if lo == 0x54:
            self.page2 = False
        if lo == 0x55:
            self.page2 = True
        if 0xE0 <= lo <= 0xE7:
            n = (lo - 0xE0) >> 1
            self.phases[n] = bool(lo & 1)
            self.step_head()
        return 0

    def step_head(self):
        cur = (self.halftrack // 1) & 3   # quarter-phase position (half-tracks)
        for d in (1, -1):
            if self.phases[(cur + d) & 3]:
                self.halftrack = max(0, min(69, self.halftrack + d))
                return

    def kbd(self):
        if self.strobe:
            return self.key | 0x80
        # only count polls from a tight "wait for key" loop, so script
        # events land when the program is idle, not mid-animation
        if self.steps - self.last_poll > 400:
            self.polls = min(self.polls, 0)
        self.last_poll = self.steps
        self.polls += 1
        if self.polls >= IDLE_POLLS:
            self.polls = 0
            self.next_event()
        return (self.key | 0x80) if self.strobe else (self.key & 0x7F)

    def next_event(self):
        while self.events:
            kind, val = self.events.pop(0)
            if kind == "key":
                self.key = val
                self.strobe = True
                return
            if kind == "dump":
                if not self.quiet:
                    print(self.screen_text(val))
            elif kind == "expect":
                if val not in self.screen_text(None):
                    self.failures.append(val)
                    print(f"!! EXPECT FAILED: {val!r}")
                    print(self.screen_text("at failure"))
            elif kind == "idle":
                self.polls = -val
                return
        raise StopIteration

    # ---- screen -------------------------------------------------------
    @staticmethod
    def decode(b):
        """Normal text as-is; inverse letters as lowercase, inverse space
        as a shaded block; MouseText as a box-drawing glyph."""
        if b >= 0x80:
            c = b & 0x7F
            return chr(c + 0x40 if c < 0x20 else c)
        if b < 0x40:
            c = b + 0x40 if b < 0x20 else b
            return "\u2592" if c == 0x20 else chr(c).lower()
        return "\u2500" if b < 0x60 else chr(b)

    def screen_rows(self):
        rows = []
        for y in range(24):
            base = 0x400 + (y & 7) * 0x80 + (y >> 3) * 0x28
            if self.col80:
                s = "".join(self.decode(self.aux[base + i]) + self.decode(self.main[base + i])
                            for i in range(40))
            else:
                s = "".join(self.decode(self.main[base + i]) for i in range(40))
            rows.append(s)
        return rows

    def screen_text(self, label):
        w = 80 if self.col80 else 40
        out = []
        if label:
            out.append(f"--- {label} ---")
        out.append("+" + "-" * w + "+")
        out += ["|" + r + "|" for r in self.screen_rows()]
        out.append("+" + "-" * w + "+")
        return "\n".join(out)

    # ---- firmware traps -------------------------------------------------
    def basl(self, line):
        base = 0x400 + (line & 7) * 0x80 + (line >> 3) * 0x28 + self.main[0x20]
        self.main[0x28] = base & 0xFF
        self.main[0x29] = base >> 8

    def home(self):
        top, bot = self.main[0x22], self.main[0x23]
        for y in range(top, bot):
            base = 0x400 + (y & 7) * 0x80 + (y >> 3) * 0x28
            for i in range(40):
                self.main[base + i] = 0xA0
                self.aux[base + i] = 0xA0
        self.main[0x24] = 0
        self.main[0x25] = top
        self.basl(top)

    def disk_read(self):
        m = self.main
        sec = m[0x3D]
        track = self.halftrack // 2
        # the real ROM compares the address field with $3D and $41 and
        # loops forever if either differs
        if m[0x41] != track or self.halftrack & 1:
            raise RuntimeError(f"boot ROM would hang: head on track {track} "
                               f"(half-track {self.halftrack}), $41={m[0x41]}")
        off = (track * 16 + PHYS2LOG[sec & 15]) * 256
        dest = m[0x26] | (m[0x27] << 8)
        for i in range(256):
            self.write(dest + i, self.disk[off + i])
        # tail of the boot ROM: next page, next sector, maybe loop
        m[0x27] = (m[0x27] + 1) & 0xFF
        m[0x3D] = (m[0x3D] + 1) & 0xFF
        self.mpu.x = m[0x2B]
        if m[0x3D] < m[0x0800]:
            self.mpu.pc = 0xC65C
        else:
            self.mpu.pc = 0x0801
        self.sectors_read += 1

    def rts(self):
        mpu = self.mpu
        mpu.sp = (mpu.sp + 1) & 0xFF
        lo = self.main[0x100 + mpu.sp]
        mpu.sp = (mpu.sp + 1) & 0xFF
        hi = self.main[0x100 + mpu.sp]
        mpu.pc = ((hi << 8) | lo) + 1

    def trap(self, pc):
        """Return True if pc was handled as a firmware call."""
        mpu = self.mpu
        if pc == 0xC65C:
            self.disk_read()
            return True
        if pc == 0xFC58:
            self.home()
        elif pc == 0xFC24:
            self.basl(mpu.a)
        elif pc == 0xFCA8:
            mpu.a = 0
        elif pc == 0xFDED:
            # only the 80-column firmware acts on ctrl-Q (go to 40 columns);
            # ctrl-R before the firmware is started is ignored by COUT
            if self.col80 and (mpu.a & 0x7F) == 0x11:
                self.col80 = False
        elif pc == 0xC300:
            self.col80 = True
            self.store80 = True
            self.main[0x21] = 80
            self.home()
        elif pc == 0xD39A:
            # Applesoft BLTU2: move [$9B,$96) so it ends just below ($94)
            m = self.main
            src = m[0x9B] | m[0x9C] << 8
            end = m[0x96] | m[0x97] << 8
            dst_end = m[0x94] | m[0x95] << 8
            n = (end - src) & 0xFFFF
            for i in range(n - 1, -1, -1):
                self.write(dst_end - n + i, self.read(src + i))
        elif pc == 0x03D0:
            raise RuntimeError("program exited to DOS ($03D0)")
        elif pc >= 0xC100:
            raise RuntimeError(f"unhandled ROM call ${pc:04X}")
        else:
            return False
        self.rts()
        return True

    # ---- run ----------------------------------------------------------
    def boot(self):
        m = self.main
        for i in range(256):
            m[0x800 + i] = self.disk[i]
        m[0x2B] = 0x60
        m[0x26], m[0x27] = 0x00, 0x09
        m[0x3D] = 1
        m[0x41] = 0
        m[0x20], m[0x21], m[0x22], m[0x23] = 0, 40, 0, 24
        self.home()
        self.sectors_read = 1
        mpu = self.mpu
        mpu.pc = 0x0801
        mpu.x = 0x60
        mpu.sp = 0xFF

    def run(self, max_steps):
        mpu = self.mpu
        steps = 0
        entered = False
        self.steps = 0
        try:
            while steps < max_steps:
                pc = mpu.pc
                if (pc >= 0xC100 or pc == 0x03D0) and self.trap(pc):
                    continue
                if pc == 0x0C00 and not entered:
                    entered = True
                    print(f"[boot] loader finished: {self.sectors_read} sectors, "
                          f"track {self.halftrack // 2}, {steps} steps")
                op = self.main[pc]
                if not self.valid[op]:
                    raise RuntimeError(f"illegal {self.cpu_name} opcode ${op:02X} at ${pc:04X}")
                if op == 0x00:
                    raise RuntimeError(f"BRK at ${pc:04X}")
                mpu.step()
                steps += 1
                self.steps = steps
            print(f"!! step limit reached at PC=${mpu.pc:04X}")
            print(self.screen_text("timeout"))
            return False
        except StopIteration:
            print(f"[done] script finished after {steps} steps")
            return not self.failures
        except RuntimeError as e:
            print(f"!! {e} after {steps} steps")
            print(self.screen_text("crash"))
            return False


def parse_script(text):
    events = []
    for line in text.splitlines():
        if line.startswith("#"):
            continue
        for tok in re.findall(r"<[^>]*>|[^<]", line):
            if tok.startswith("<"):
                body = tok[1:-1]
                word, _, rest = body.partition(" ")
                if word in KEYMAP:
                    events.append(("key", KEYMAP[word]))
                elif word == "DUMP":
                    events.append(("dump", rest or "screen"))
                elif word == "EXPECT":
                    events.append(("expect", rest))
                elif word == "IDLE":
                    events.append(("idle", int(rest)))
                else:
                    raise ValueError(f"unknown token {tok}")
            elif tok not in "\r\n":
                events.append(("key", ord(tok.upper())))
    return events


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("disk")
    ap.add_argument("--cpu", default="6502", choices=["6502", "65C02"])
    ap.add_argument("--cols", type=int, default=40)
    ap.add_argument("--script")
    ap.add_argument("--keys", default="")
    ap.add_argument("--max-steps", type=int, default=60_000_000)
    ap.add_argument("--quiet", action="store_true", help="skip <DUMP> output")
    args = ap.parse_args()

    disk = open(args.disk, "rb").read()
    m = Machine(disk, args.cpu, args.cols)
    text = open(args.script).read() if args.script else ""
    m.quiet = args.quiet
    m.events = parse_script(text + "\n" + args.keys)
    m.boot()
    ok = m.run(args.max_steps)
    if ok and m.col80 != (args.cols == 80):
        print(f"!! expected {args.cols} columns, screen is {'80' if m.col80 else '40'}")
        ok = False
    print("PASS" if ok else "FAIL")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
