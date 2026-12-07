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

The tracer does not follow switch jump tables by itself. Every compiler switch table in all
eight banks has been marked by hand (`@data`/`@code` in `symbols/bankN.sym`), so each bank's
count includes its games. A first naming pass over all eight banks has named about a third of
all routines (each name carries its evidence as a comment). Bank 7 (Education) is nearly done;
the large play-loop routines of the action and sports games are mostly still unnamed.
Propagated names keep the prefix of the game they were first named in and say "(propagated from
bank N ...)", so a name like `supermemory_*` in another bank means "same code as Super Memory".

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
- [~] SPU audio (`src/spu.c`: PCM, ADPCM, envelopes, beat IRQ, WAV output; ADPCM36 and the exact compressor still to do; song-loop dropout fixed: a beat-counter write of 0 with the IRQ enabled now raises the beat IRQ)
- [x] Timers: no game or the menu uses them (all timer IRQ vectors point at a lone RETI; no timer register is touched). The uneven game clocks come from the games' own code; see docs/hardware.md "Time sources and game clocks"
- [x] IRQ sources other than vblank (IRQ4 SPU beat; IRQ0–3, 6, 7 and FIQ are unused by the ROM)
- [ ] I2C / EEPROM save data
- [ ] SDL / interactive frontend
- [ ] Cycle-accurate timing
- [ ] Savestates

## Documentation and tools (weight 30%)

- [x] docs/ppu.md
- [x] docs/hardware.md
- [x] docs/menu.md (catalog table and game launch)
- [x] docs/memory-map.md (address map, I/O index, RAM map with evidence)
- [ ] docs/unsp-isa.md
- [x] docs/spu.md (spec from vendor docs, plus emulator status)
- [x] docs/game-list.md (all 220 menu entries with catalog numbers and program IDs, plus docs/game-list.csv)
- [x] One wiki article per game: all 220 menu titles plus the 5 hidden games (index: wiki/README.md)
- [~] Unused-content write-ups (menu done: hidden games (played, see wiki/games/), test mode (wiki/menu/test-mode.md), name-only titles, battery icons, developer lists; games to do)
- [~] BYOR asset dumper (extracts from your own dump, writes nothing to the repo): `myac220emu -H DIR` harvests what the game draws; static dumper still to do
- [~] Meta-sprite compiler: `-H` composes the sprite-record blocks the game DMAs from ROM (menu verified); games that build sprites with CPU writes still to do

<!-- disasm-cache: date=2026-12-07 bank0=660/1984 bank1=519/2644 bank2=701/1680 bank3=349/1744 bank4=427/2098 bank5=343/1228 bank6=384/573 bank7=631/669 -->

## Planned once the disassembly is complete (not counted in the total)

- [ ] `tools/extract_games.py`: split the user's own dump into one standalone package per game
  (BYOR: it reads the ROM you supply and writes outside the repo; nothing is committed). For each
  catalog entry it would take the game's program bank, the shared shell code every bank carries
  (SPU driver, hand-off, exit overlay), the game's graphics and sound ranges, and a small boot stub
  that does the menu's hand-off (CHIP block, catalog number, 0x707F bits) so the game starts
  without the menu. Needs, per game: the full routine and data ranges it reaches, its RAM use, and
  its settings-screen hand-over where it has one.
- [ ] Port-oriented output from the same script (assets in plain formats plus per-game notes), as
  the starting point for ports such as GBA. Known gaps to plan for: the GBA screen is 240×160
  against this unit's 320×240, the GBA has 256 KB of external work RAM and 96 KB of VRAM, and its
  cartridge window is 32 MiB, while each game bank here is 16 MiB and the 32-channel SPU would have
  to be mixed in software. The u'nSP code would need rewriting or static recompilation for the
  GBA's ARM CPU.
