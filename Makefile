CC      ?= cc
CFLAGS  ?= -std=c99 -O2 -Wall -Wextra
BUILD   := build

CORE    := src/unsp.c src/cpu.c src/soc.c src/ppu.c src/spu.c src/eeprom.c src/png.c

all: $(BUILD)/myac220emu $(BUILD)/myac220dasm

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/myac220emu: $(CORE) src/main_emu.c src/*.h | $(BUILD)
	$(CC) $(CFLAGS) -o $@ $(CORE) src/main_emu.c -lm

$(BUILD)/myac220dasm: src/unsp.c src/dasm.c src/*.h | $(BUILD)
	$(CC) $(CFLAGS) -o $@ src/unsp.c src/dasm.c

clean:
	rm -rf $(BUILD)

.PHONY: all clean
