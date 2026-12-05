# Lunar Frontier

A turn-based colony-building game for the Apple IIe, written in C with
[cc65](https://cc65.github.io/). You command the first human settlement on
the Moon for **MESSA** (the Moon Exploration, Settlement & Snacks
Administration). Keep your crew breathing, fed and housed through the
two-week lunar night, explore with rovers, research new technology, and grow
the outpost until MESSA signs the Lunar Charter.

The game is built twice from the same source:

| Disk image | Machine | CPU | Display |
|---|---|---|---|
| `dist/LunarFrontier-IIe.dsk` | Original Apple IIe | 6502 | 40 columns |
| `dist/LunarFrontier-IIe-Enhanced.dsk` | Enhanced Apple IIe (needs an 80-column card) | 65C02 | 80 columns, MouseText |

Both are self-booting 140K 5.25" images (DOS 3.3 sector order). They don't
need DOS or ProDOS. The player's manual is in [MANUAL.md](MANUAL.md).

## Playing

Boot either `.dsk` in drive 1 (slot 6) of an Apple IIe emulator such as
AppleWin, MAME (`apple2e` / `apple2ee`), or Apple2js, or write it to a real
floppy. The game shows `LUNAR FRONTIER LOADING...`, then starts the intro.
Press any key to move through the intro, or ESC to skip it.

Quick controls: arrows or `I J K M` move the cursor, `B` build, `D`
demolish, `R` research, `S` supply office, `V` drive rovers, `C` jump to the
lander, `E` end the turn, `?` help.

## Building

Requirements: `cc65` (V2.18 or newer), `python3`, and `make`.

```sh
cd lunar-frontier
make          # builds both disk images into dist/
make test     # boots both disks in the headless test emulator
make clean
```

The automated tests use `py65` (`pip install py65`).

## Project layout

```
lunar-frontier/
  src/        game source (C89, cc65)
    game.h      shared constants, layout, prototypes
    data.c      buildings, terrain, research, and supply tables
    state.c     global game state, small string builder
    map.c       map generation, fog of war, map drawing
    sim.c       economy, turns, building, rovers, events, win/lose
    ui.c        status bar, side panel, message log, menus, help
    intro.c     opening cutscene
    main.c      main loop and key handling
  boot/       256-byte boot loader (ca65) and its linker config
  cfg/        linker config for the game image
  tools/
    mkdisk.py   builds the .dsk from the boot sector and game binary
    a2emu.py    headless Apple IIe test emulator (py65)
  tests/      keystroke scripts run by `make test`
  dist/       built disk images
```

## How it works

- **No DOS.** Track 0 sector 0 holds a custom loader. The Disk II boot ROM
  loads it to `$0800`. The loader then calls the ROM's own sector-read
  routine (`$Cn5C`) to load the game image to `$0C00`. It reads with a 2:1
  interleave and steps the head itself.
- **The ROM read checks the track as well as the sector.** It compares the
  address field with `$3D` (sector) and `$41` (track), so the loader updates
  `$41` after every head step. If it doesn't, the boot hangs on the loading
  screen.
- After loading, the loader turns off the drive motor and sets HIMEM
  (`$73/$74`) to `$BF00`. It also clears `$BF00` so the cc65 runtime doesn't
  think ProDOS is present. Then it jumps to `$0C00`.
- The game must never exit: cc65's exit path jumps to DOS at `$03D0`, which
  isn't there.
- The original IIe build uses cc65's `apple2` target. That target
  upper-cases characters `$60-$7F`, so the cutscene art avoids `|` and
  lowercase letters on that build.
- The enhanced build calls `videomode(VIDEOMODE_80COL)`, which starts the
  80-column firmware at `$C300`.

### Test emulator

`tools/a2emu.py` is a small emulator built only for this game, not a
general Apple II emulator. It runs the real 6502 or 65C02 code with py65 and
models 64K main RAM, the auxiliary text page (80STORE/PAGE2), the keyboard,
and the Disk II stepper. It replaces the ROM routines the game calls (HOME,
VTABZ, WAIT, COUT, BLTU, `$C300`, and the disk read) with Python versions.
It stops with an error if code calls any other ROM address, runs an opcode
the selected CPU doesn't have, or would make the real boot ROM hang.

Script syntax for `--script` / `--keys`: plain characters are typed; special
tokens are `<ESC> <RET> <LEFT> <RIGHT> <UP> <DOWN> <SPC>`,
`<DUMP label>` (print the screen), `<EXPECT text>` (fail unless the text is
on screen), and `<IDLE n>`. Inverse text appears in lowercase in dumps.

```sh
python3 tools/a2emu.py dist/LunarFrontier-IIe-Enhanced.dsk --cpu 65C02 --cols 80 \
    --keys "<ESC><DUMP start>"
```

## Limitations

- There's no save game, because no DOS is loaded.
- The disks have been tested in the bundled emulator, not on real hardware.
