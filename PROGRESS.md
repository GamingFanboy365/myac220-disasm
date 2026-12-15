# Progress checklist

This file feeds the progress figure in the README. `tools/progress.py` reads it,
adds the disassembly measurement and writes the README block.

How the total is computed:

- Each area has a weight in its heading; the weights add up to 100%.
- **Disassembly** is measured, not ticked: routines found by `myac220dasm` in all
  8 flash banks that have a name in `symbols/bankN.sym`, divided by all routines
  found. See the docstring of `tools/progress.py` for the exact rule. Better
  tracing finds more routines, so this figure can go down as well as up.
- The other areas are checklists. `[x]` = 1, `[~]` = 0.5 (partly done),
  `[ ]` = 0, `[n/m]` = n/m of one item. Area score = sum / number of items.
- Total = sum of weight x area score.

Tick an item only when it works (emulator) or is written and committed (docs).

## Disassembly (weight 40%)

Measured by `tools/progress.py --rom ROM`; nothing to tick here.

The tracer does not follow switch jump tables by itself, so they are marked by hand
(`@data`/`@code` in `symbols/bankN.sym`) and each bank's count includes its games. Every
bank has now been swept for dispatches in reachable code; the tables still unmarked all sit in
code nothing calls (listed in the naming-pass reports, not marked, because marking them would
only trace dead code). The tracer also stops at far-callback calls (`POP SR, PC FROM [R3]`),
so their return points are marked `@code` where the code is reached (three in bank 0, one in
bank 1).

Eleven naming passes have been made, and every routine the disassembler discovers in all 8
banks now has a name (each name carries its evidence as a comment, tagged *(code)*,
*(observed)* or *(inferred)*). About two dozen names are only partly certain, and each says so
in its comment: mostly objects that never came on screen in the emulator, or values the code
writes and nothing reads. A few named entries are continuation labels (`*_partN`, `*_exit`),
not routines: the rest of a function reached by a `PC = 0xXXXX` jump over words the tracer did
not follow. Being named is not the same as being fully understood: some large routines (Puzzle
Ball's fit code, Escape the Trap's piece-reshape case list) are named by role without every case
mapped.

Library names are copied between banks by `tools/propagate_syms.py`; game-specific names are
only copied into the same game, because two games built on one template often use identical
code for different things. A hand name always wins over a copied one; the three conflicts the
tool reports (bank 3 0x040051, and the x/y map-view scroll pair bank 1 0x084596 / bank 4
0x05A3F1) are known and correct.

## Emulator (weight 30%)

- [x] CPU core: every u'nSP 2.0 instruction the ROM uses
- [x] Boots to the menu title screen
- [x] Input (port C buttons)
- [x] PPU text layers
- [x] PPU sprites
- [x] Palette and fades
- [x] DMA
- [x] Flash bank switching and game launch
- [x] Low-battery and power-sense GPIO
- [x] All 21 main-menu entries launch
- [x] All 220 menu entries launch (`-c N` sweep: each stays in its program; 24 checked by eye)
- [x] SPU audio (`src/spu.c`: PCM, ADPCM, envelopes, beat IRQ, WAV output; the compressor per the vendor guides (every game runs it with the same settings: peak, threshold 1/64, ratio 1/7, 3 ms attack), with its undocumented details marked ASSUMPTION in docs/spu.md. ADPCM36 is not needed: no sample header in the ROM has the ADPCM36 flag and no run selects it (all 220 entries traced); a channel started in that mode stops and is logged, because no document gives the decoder)
- [x] Timers: no game or the menu uses them (all timer IRQ vectors point at a lone RETI; no timer register is touched). The uneven game clocks come from the games' own code; see docs/hardware.md "Time sources and game clocks"
- [x] IRQ sources other than vblank (IRQ4 SPU beat; IRQ0–3, 6, 7 and FIQ are unused by the ROM)
- [x] I2C / EEPROM save data: no game saves anything. The only serial device is a configuration store at I2C address 0x7A on port B bits 5/6, read and written back once at the menu's cold start (settings: volumes, volume-key swap, LCD setup); modelled in `src/eeprom.c` (`-E FILE`). See docs/hardware.md "Serial bus on port B"
- [x] SDL / interactive frontend (`make sdl` -> `build/myac220sdl`, [docs/frontend.md](docs/frontend.md)): window with integer scaling and fullscreen, sound paced by the audio device, keyboard and game controller, savestate hotkeys, pause, frame advance, fast forward, screenshots; the runner's launch options. Frames and WAV byte-identical to `myac220emu` with the same input (tested headless with SDL's dummy drivers). Reported by the user on a Linux Mint 20 desktop: menu at a steady 60 fps in a real window, music and sound effects correct (after idle-loop skipping; 38 fps before). A game controller has not been tried yet
- [x] Cycle timing from the vendor documents: per-instruction cycle counts (unSP Programmer's Guide Table 6.3), wait states with the flash chip-select set to 12 cycles per access (P_MCS0_Ctrl), eight of the pipeline-stall rules, interrupt sampling rules, 96 MHz from P_PLLN, and an exact 1,600,000-cycle frame of 263 lines (docs/unsp-isa.md §11-12, docs/hardware.md "Timing"). The instruction cache is assumed always to hit, because no document gives its miss cost; with no cache at all, four games would drop frames. All 225 catalog entries still launch, and no game's frame work overruns except Gobang's move search, which also did before. A decoded-instruction cache keeps the core above real time (74-88 fps here) with byte-identical output
- [x] Savestates (`-S FILE[@N]`, `-L FILE`; versioned chunked format in `soc_save_state`; resumed runs give identical PNG frames and WAV)

## Documentation and tools (weight 30%)

- [x] docs/ppu.md
- [x] docs/hardware.md
- [x] docs/menu.md (catalog table and game launch)
- [x] docs/memory-map.md (address map, I/O index, RAM map with evidence)
- [x] docs/unsp-isa.md (u'nSP 2.0 reference from the vendor manuals and src/, with ROM usage counts; lists where the core differs from the manuals)
- [x] docs/spu.md (spec from vendor docs, plus emulator status)
- [x] docs/game-list.md (all 220 menu entries with catalog numbers and program IDs, plus docs/game-list.csv)
- [x] One wiki article per game: all 220 menu titles plus the 5 hidden games (index: wiki/README.md)
- [x] Unused-content write-ups: menu (wiki/menu/unused-content.md, test mode) and every game (wiki/unused-content-games.md; `tools/find_unused.py` dead-code / unset-state / key-combo scan, finds confirmed in the emulator). Still open: unused sound, sprite and text entries; running the single unreached routines
- [x] BYOR asset dumper (extracts from your own dump, writes nothing to the repo): `myac220emu -H DIR` harvests what the game draws; `tools/dump_assets.py` extracts statically every graphics resource (tilemaps, tile sheets, meta-sprite frames, sprite characters, palette sets) and sound library (sfx, instrument and drum samples as WAV, songs indexed) per bank, with a manifest by catalog number; formats in [docs/assets.md](docs/assets.md). Checked against `-H` (all harvested sprites and meta-sprites decode to the same pixel indices) and against `src/spu.c` (every sample bit-exact). Still open: sprites and layers the game code builds itself, run-time palette choice, rendering songs to audio
- [x] Meta-sprite compiler: `-H` composes the sprite-record blocks a game DMAs from ROM into the sprite buffer and, since this pass, the blocks it loads into its own RAM with `metasprite_load` and copies in each frame with `sprite_put_clipped` (22 of 69 surveyed games; no game computes records itself). The menu's output is unchanged; over 95 games, 25 of 3,036,243 sprite-frames stay ungrouped. Objects shown for under 30 frames are still skipped (docs/assets.md §1.4)

<!-- disasm-cache: date=2026-12-15 bank0=1999/1999 bank1=2646/2646 bank2=1680/1680 bank3=1746/1746 bank4=2100/2100 bank5=1228/1228 bank6=573/573 bank7=669/669 -->

## Planned once the disassembly is complete (not counted in the total)

- [x] `tools/extract_games.py`: one standalone, bootable 16 MiB flash image per game (225: the
  220 menu titles and the 5 hidden games), cut from the user's own dump and written outside the
  repo (BYOR). Each image is the game's bank with `boot_read_program_id` (57 words, the same code
  in all 8 banks) rewritten so a cold boot writes the menu's hand-off itself (CHIP block, start
  catalog, volume, program ID, 0x7841 and 0x707F bits) and a warm boot keeps the game's own
  hand-off. Checked in the emulator: one game from every bank (Tennis, FreeCell, Diamond Forest,
  Pirate Landing, Ice Hockey, Gold Miner, Heroic Prince, Crazy Moto, Memory Test) gives the same
  PNG frames and WAV over 1,500 frames as `-c` on the full ROM; Tennis Settings still reboots into
  Tennis; quitting from the exit dialog restarts the game (Ice Hockey, Tennis). Limits: the
  settings screens of 7 games (Ice Hockey, Curling, Run, Fencing, Swim, Trampoline, Fishing) are
  in the menu bank, so those images start at the game with its default settings, like `-c N`;
  bank 0 images still hold the menu, which a settings screen's Back key can reach. Not tried on
  real hardware. The emulator now repeats a power-of-two ROM smaller than 128 MiB through the
  whole flash space, as a chip without the top address lines would.
- [x] `tools/port_kit.py`: a porting kit per game, the starting point for ports such as GBA
  (BYOR, written outside the repo). Per game: the trimmed annotated listing (`code/game.asm`, the
  routines named with the game's prefix or reached only from its handlers; `code/shared.asm`, the
  library and shell routines it calls), `routines.csv` with sizes and callers, the direct RAM
  operands of its own routines and the I/O registers it touches (named from docs/memory-map.md),
  an index into one shared per-bank asset dump (sounds and songs tied to the game one by one,
  graphics by resource), its wiki article, and generated notes (identity, controls, the symbol
  files' notes on it, what a port must replace). `--image` adds the bootable image and
  `--harvest N` marks the frames and sprites an emulator run draws. Building it found 15 graphics
  resources without tilemaps that `dump_assets.py` had missed (Ice Hockey's own sprites among
  them); the dumper now finds them (238 resources, docs/assets.md). Known gaps for a GBA port:
  240×160 screen against 320×240, 256 KB of external work RAM and 96 KB of VRAM, a 32 MiB
  cartridge window, the 32-channel SPU to be mixed in software, and the u'nSP code to be rewritten
  or translated ahead of time for the ARM CPU.
