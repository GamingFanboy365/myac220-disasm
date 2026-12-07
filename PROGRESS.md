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

Read the per-bank figures with care. The tracer does not follow switch jump tables, so a bank
only shows the code reachable without them. Bank 0's 220 tables have been marked by hand
(`@data`/`@code` in `symbols/bank0.sym`), so its count includes its games. Banks 1–4 show
about 98–100% named only because their game code, which sits behind the main switch
(e.g. the table at 0x8194), is not traced yet. The figure will drop when those tables are
marked.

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
- [~] SPU audio (`src/spu.c`: PCM, ADPCM, envelopes, beat IRQ, WAV output; ADPCM36 and the exact compressor still to do)
- [ ] Timers
- [~] IRQ sources other than vblank (IRQ4 SPU beat done; timers not yet)
- [ ] I2C / EEPROM save data
- [ ] SDL / interactive frontend
- [ ] Cycle-accurate timing
- [ ] Savestates

## Documentation and tools (weight 30%)

- [x] docs/ppu.md
- [x] docs/hardware.md
- [x] docs/menu.md (catalog table and game launch)
- [ ] docs/memory-map.md
- [ ] docs/unsp-isa.md
- [x] docs/spu.md (spec from vendor docs, plus emulator status)
- [x] docs/game-list.md (all 220 menu entries with catalog numbers and program IDs, plus docs/game-list.csv)
- [0/220] One wiki article per game (220 advertised titles)
- [~] Unused-content write-ups (menu done: hidden games, test mode, name-only titles, battery icons, developer lists; games to do)
- [~] BYOR asset dumper (extracts from your own dump, writes nothing to the repo): `myac220emu -H DIR` harvests what the game draws; static dumper still to do
- [~] Meta-sprite compiler: `-H` composes the sprite-record blocks the game DMAs from ROM (menu verified); games that build sprites with CPU writes still to do

<!-- disasm-cache: date=2026-12-07 bank0=279/1984 bank1=128/128 bank2=126/128 bank3=126/128 bank4=126/128 bank5=177/913 bank6=157/342 bank7=161/495 -->
