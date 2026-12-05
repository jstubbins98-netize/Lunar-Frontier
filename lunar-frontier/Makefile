# LUNAR FRONTIER - Apple IIe build
#   make          build both disk images into dist/
#   make test     run the headless emulator smoke tests
#   make clean

SRC    := $(wildcard src/*.c)
HDR    := src/game.h
CFLAGS := -O -Or -Cl
BUILD  := build
DIST   := dist

ORIG_BIN := $(BUILD)/lunar-iie.bin
ENH_BIN  := $(BUILD)/lunar-iie-enhanced.bin
BOOT_BIN := $(BUILD)/boot.bin

ORIG_DSK := $(DIST)/LunarFrontier-IIe.dsk
ENH_DSK  := $(DIST)/LunarFrontier-IIe-Enhanced.dsk

all: $(ORIG_DSK) $(ENH_DSK)

$(BUILD) $(DIST):
	mkdir -p $@

$(BOOT_BIN): boot/boot.s boot/boot.cfg | $(BUILD)
	cl65 -t none -C boot/boot.cfg -o $@ boot/boot.s

$(ORIG_BIN): $(SRC) $(HDR) cfg/lunar.cfg | $(BUILD)
	cl65 -t apple2 $(CFLAGS) -C cfg/lunar.cfg -m $(BUILD)/lunar-iie.map -o $@ $(SRC)

$(ENH_BIN): $(SRC) $(HDR) cfg/lunar.cfg | $(BUILD)
	cl65 -t apple2enh $(CFLAGS) -C cfg/lunar.cfg -m $(BUILD)/lunar-iie-enhanced.map -o $@ $(SRC)

$(ORIG_DSK): $(BOOT_BIN) $(ORIG_BIN) tools/mkdisk.py | $(DIST)
	python3 tools/mkdisk.py $(BOOT_BIN) $(ORIG_BIN) $@

$(ENH_DSK): $(BOOT_BIN) $(ENH_BIN) tools/mkdisk.py | $(DIST)
	python3 tools/mkdisk.py $(BOOT_BIN) $(ENH_BIN) $@

test: all
	for t in tests/*.keys; do \
	  echo "== $$t"; \
	  python3 tools/a2emu.py $(ORIG_DSK) --quiet --cpu 6502 --script $$t && \
	  python3 tools/a2emu.py $(ENH_DSK) --quiet --cpu 65C02 --cols 80 --script $$t || exit 1; \
	done

clean:
	rm -rf $(BUILD) src/*.o boot/*.o

.PHONY: all test clean
