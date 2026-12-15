CC      ?= cc
CFLAGS  ?= -std=c99 -O2 -Wall -Wextra
BUILD   := build

CORE    := src/unsp.c src/cpu.c src/soc.c src/ppu.c src/spu.c src/eeprom.c src/png.c

all: $(BUILD)/myac220emu $(BUILD)/myac220dasm

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/myac220emu: $(CORE) src/main_emu.c src/*.h | $(BUILD)
	$(CC) $(CFLAGS) -o $@ $(CORE) src/main_emu.c -lm

# Optional interactive frontend (needs SDL2; see docs/frontend.md).  Not
# part of `all`, so a plain `make` works without SDL installed.  Override
# SDL_CFLAGS / SDL_LIBS if sdl2-config is not on the PATH.
SDL_CONFIG ?= sdl2-config
SDL_CFLAGS ?= $(shell $(SDL_CONFIG) --cflags)
SDL_LIBS   ?= $(shell $(SDL_CONFIG) --libs)

sdl: $(BUILD)/myac220sdl

$(BUILD)/myac220sdl: $(CORE) src/main_sdl.c src/*.h | $(BUILD)
	$(CC) $(CFLAGS) $(SDL_CFLAGS) -o $@ $(CORE) src/main_sdl.c $(SDL_LIBS) -lm

$(BUILD)/myac220dasm: src/unsp.c src/dasm.c src/*.h | $(BUILD)
	$(CC) $(CFLAGS) -o $@ src/unsp.c src/dasm.c

clean:
	rm -rf $(BUILD)

.PHONY: all clean sdl
