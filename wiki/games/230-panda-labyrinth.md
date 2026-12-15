# Panda Labyrinth (PANDA LABYRINTH)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 230 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → PUZZLE, entry 19 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 230` |

A box-pushing puzzle on floating isometric walkways: a panda pushes wooden crates, and level 1
has two crates and two magenta-topped tiles, so the aim is probably to push each crate onto a
magenta tile *(observed: pushing; inferred: the goal)*. That is the scheme of Sokoban (checked
with a web search: [Wikipedia, "Sokoban"](https://en.wikipedia.org/wiki/Sokoban)); see also
[Move Box](014-move-box.md). Program 0x41 also runs [Super Brick](223-super-brick.md),
[Seize Jewelry](222-seize-jewelry.md), [Greedy Girl](229-greedy-girl.md),
[Good Fisherman](218-good-fisherman.md), [Open Gold Box](221-open-gold-box.md),
[Gas Station](226-gas-station.md), [Cake Store](232-cake-store.md),
[Motocross](220-motocross.md), [Dodgeball](228-dodgeball.md),
[Beach Volleyball](231-beach-volleyball.md), [Cake Party](215-cake-party.md),
[Super Porter](225-super-porter.md) and other games.

Code entry points *(code, bank 4)*:

- `main` case 230 at 0x08E491 calls **`pandalabyrinth_main` (0x020000)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08E49A).
- The twin case 330 at 0x08E49F reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- "LEVEL 01" banner and a **LEVEL 01** title bar at the top; **TIME 00:00** at bottom right
  counting up at about real time.
- The walkways are pale-green cubes floating over a dark spiral. On level 1: the panda starts on
  a light-blue tile, two wooden crates stand nearby, two cubes have magenta tops, and at the top
  right a stack of white panels and an orange cube mark the far end (exit? *(inferred)*).
- Each D-pad press moves the panda one cube; walking into a crate pushes it one cube.
- B restarted the level ("LEVEL 01" banner, TIME back to 00:00).
- *(code, bank 4, seventh pass)* A D-pad step checks the cell ahead; a crate there is pushed one
  cell on if the cell beyond is free (`pandalabyrinth_try_move` 0x020DD3,
  `pandalabyrinth_push_crate` 0x022374, sfx 0x3A). The **exit** is the maze cell of type 5: when
  the panda stands on it the level is cleared (`pandalabyrinth_panda_still` 0x02163B). Each maze
  cell holds a type and up to two objects (crates, the panda and five other object groups with
  their own sprites); moving an object in or out of a cell runs a trigger check on that cell
  (0x0245A2, not traced).

- *(Tenth pass; code, and observed by patching each group's routine out with the level set in
  [0x1602].)* The **five other object groups** are white barriers (0x1759,
  `pandalabyrinth_update_barriers` 0x023BE4), pink floor spikes (0x1782, level 10,
  `pandalabyrinth_update_spikes` 0x023E29), a pink button (0x17ED, levels 5 and 7,
  `pandalabyrinth_update_button` 0x02405A), red walking creatures (0x1842,
  `pandalabyrinth_update_creatures` 0x022905) and grey dotted floor tiles (0x1837, level 5,
  `pandalabyrinth_update_tiles` 0x02415D). Plates link to up to three barriers or spike groups
  (link table 0x17B2), so pressing a plate opens a way *(inferred)*. On LEVEL 05 the button
  toggles and moves the two grey tiles (`pandalabyrinth_level5_button` 0x0248B2) *(code)*.
- *(Eleventh pass, code.)* The maze drawer uses another frame (8, 6 or 7 for cell types 0, 1, 2)
  for a cell whose left and lower neighbours are both empty (type 0) or both filled (types 1 and 2)
  (`pandalabyrinth_cell_corner_variant` 0x020BF3); that this frame is a corner piece is *inferred*.

## Controls

| Button | Action |
|--------|--------|
| D-pad | walk / push a crate *(observed)* |
| B | restart the level *(observed)* |
| A | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL nn → play *(observed)*. Solving the level was not achieved. In code there are **10 levels**
(10 mazes), then two final banners and the menu; there is no failure state, and the TIME is an
elapsed-time count (one step per 30 game frames, real seconds at the 2-frame wait) *(code, bank 4,
`pandalabyrinth_state_level_clear` 0x0201B7)*. A acts on the cell in front of the panda (sfx 0x2C)
(`pandalabyrinth_handle_input` 0x020237); what it does there was not traced.

## Graphics

*(observed)* Pre-rendered-looking 3D cubes with soft shading, a panda sprite, a metallic title
bar with orange outlined digits, a small blue timer box.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 98–119 sample starts per 300 frames, 14
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*. The diagonal isometric view means each D-pad direction maps to one grid
  axis; which screen diagonal each button takes was not written down.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `pandalabyrinth_main` / `pandalabyrinth_init` | 0x020000 / 0x02004E | per-frame handler / set-up on entry (music 0x0F) |
| `pandalabyrinth_load_level` | 0x0200BA | state 0: maze for level 1–10 (pointer [0x1758]) |
| `pandalabyrinth_level_intro` | 0x02048D | state 1: LEVEL nn banner |
| `pandalabyrinth_state_play` / `pandalabyrinth_handle_input` | 0x020178 / 0x020237 | state 2: D-pad move, A act, B restart |
| `pandalabyrinth_draw_time` | 0x020561 | elapsed time m:ss |
| `pandalabyrinth_state_level_clear` | 0x0201B7 | state 3: next level, or state 4 after 10 |
| `pandalabyrinth_state_game_end` | 0x020400 | state 4: final banners → menu |
| [0x1601] / [0x1600] / [0x1602] | RAM | state / frames in the state / level |
| [0x1604] | RAM | elapsed time in seconds (max 59:59) |
| `pandalabyrinth_build_maze` / `pandalabyrinth_draw_maze` | 0x02060F / 0x020A3A | cell map and object groups / one cube per cell |
| `pandalabyrinth_cell_corner_variant` | 0x020BF3 | picks the other cube frame by the left and lower neighbours |
| `pandalabyrinth_try_move` / `pandalabyrinth_push_crate` | 0x020DD3 / 0x022374 | a step; push a crate one cell (sfx 0x3A) |
| `pandalabyrinth_update_panda` / `pandalabyrinth_panda_still` | 0x0215FF / 0x02163B | panda states 0–4; the exit cell (type 5) clears the level |
| `pandalabyrinth_update_crates` / `pandalabyrinth_crate_follow` | 0x022195 / 0x022235 | crates; a pushed crate slides with the panda |
| 0x1606 / 0x1826 | RAM | cell map (row × 0x1A + col × 2) / crate records |
| `pandalabyrinth_update_barriers` / `_spikes` / `_button` / `_creatures` / `_tiles` | 0x023BE4 / 0x023E29 / 0x02405A / 0x022905 / 0x02415D | the five other object groups (0x1759, 0x1782, 0x17ED, 0x1842, 0x1837) |
| `pandalabyrinth_level5_button` | 0x0248B2 | level 5: the button moves the two grey tiles |
| 0x17B2 | RAM | plate links: up to three barriers or spike groups each |

## Open questions

- Which cell type the orange cube at top right is (the exit is type 5 *(code)*), and what the
  cell trigger check (0x0245A2) does, for example whether crates on the magenta tiles open a way (plates are linked to barriers and spikes
  *(code)*, so probably they do *(inferred)*).
  Whether there is an undo.
