# Move Box (MOVE BOX)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 14 |
| Program ID | 0x02 |
| Flash bank | 0 (the menu bank) |
| Menu path | Mini Game → PUZZLE, entry 2 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 14` |

A box-pushing puzzle: a boy walks around a walled room and pushes wooden crates onto holes in
the ground. This is the scheme of Sokoban, where boxes can only be pushed, never pulled, and
the puzzle is solved when every box is on a storage square (checked with a web search:
[Wikipedia, "Sokoban"](https://en.wikipedia.org/wiki/Sokoban)); no link between the two was
checked. Program 0x02 also runs [Tennis](010-tennis.md), [Golf](012-golf.md),
[Shudu](013-shudu.md), 100 Floor, [Benthal Jewel](017-benthal-jewel.md) and
[Linking Pet](018-linking-pet.md).

Code entry points *(code, bank 0)*: the menu's screen dispatcher sends screen 14 to 0x0A16AA,
which calls **`movebox_main` (0x060000)**, then the battery icon routine, sets
0x1FED/0x1FEE/0x1FEF, and calls the frame wait 0x0A6E50 with argument 2 (call at 0x0A16B9):
logic every second frame.

## Gameplay

*(observed)*

- **SELECT LEVEL** with a number (01) and arrows; A confirms. A "LEVEL 01" banner follows.
- HUD at top right: **LEVEL 01** and **STEP 000**.
- Level 1 is a small room of white stone blocks on a lawn: two crates side by side, two
  round holes on the left, and the boy (red cap, blue overalls) below the crates.
- Every step adds 1 to STEP. Walking against a wall does not count.
- The level was not solved in the runs, so the clear screen was not seen.
- *(code, bank 0, fourth pass)* **STEP is the length of the undo history**, not a plain step
  counter: each step is stored in a ring of [0x17C4] entries and counted in [0x17C5] (at most
  [0x17C4] − 1; `movebox_push_history` 0x0613C8), A takes the last step back and lowers the count
  (`movebox_undo_step` 0x0618BD, which also pulls a pushed crate back), and the HUD draws that
  count as STEP (`movebox_draw_hud` 0x0604BA). This fits the observed STEP 002 → 001 on A. Since
  the ring has a fixed size, STEP stops growing at its limit and the oldest steps can no longer be
  undone *(inferred from the ring)*; the size [0x17C4] was not read.
- *(code, bank 0, ninth pass)* **Critters in the holes.** Each goal hole has a critter (sprite
  0x8E). It pops out at random once its wait has run out (60–179 frames at the level start,
  120–149 after that), but only while nothing covers the hole (`movebox_update_holes` 0x06293E,
  `movebox_init_holes` 0x062B8B). When the boy or a crate moves onto a hole whose critter is out,
  the critter goes back in with sfx 0x43 and the hole gets a new wait (`movebox_cover_hole`
  0x060BD3). *(observed)* With 0x06293E patched to return at once, the critter at the left goal
  is not drawn.
- *(code, ninth pass)* **Board cells** (`movebox_move_cell` 0x061267): 0 floor, 1 goal, 2 wall,
  3 boy, 4 boy on a goal, 5 crate, 6 crate on a goal. A move turns the cell left behind back into
  goal or floor.

## Controls

| Button | Action |
|--------|--------|
| D-pad | walk / push a crate *(observed)* |
| A | take back one step (STEP 002 → 001, the boy moved back) *(observed)*; confirms the level choice; on SELECT LEVEL Left/Right change the level, with wrap *(code)* |
| B | restart the level (STEP back to 000, boy and crates at the start) *(observed)*; on SELECT LEVEL: leave to the menu *(code, `movebox_level_select_input` 0x061B89)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

SELECT LEVEL → LEVEL nn → play *(observed)*. The number of levels and the level-clear screen
were not checked.

## Graphics

*(observed)* A lawn with four-leaf clovers, purple mushrooms and flower borders; walls of white
cobbles; the HUD in small blue and red pixel letters.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 38–58 sample starts per 300 frames, 13
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*; A = one-step undo, B = restart; the move history is a ring buffer whose
  count is the STEP display *(code)*.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `movebox_main` | 0x060000 | per-frame handler (screen 14) |
| `movebox_init_vars` | 0x06015F | clear_ram_1600, state words 0x17B9–0x17C4 |
| `movebox_level_select_input` | 0x061B89 | Left/Right level, A start, B leave |
| `movebox_play_input` | 0x061407 | D-pad step, A undo, B restart |
| `movebox_push_history` / `movebox_undo_step` | 0x0613C8 / 0x0618BD | step ring; undo |
| `movebox_draw_hud` | 0x0604BA | LEVEL and STEP (= history count) |
| `movebox_move_cell` | 0x061267 | moves the boy or a crate one cell; cell kinds 0–6 |
| `movebox_init_holes` / `movebox_update_holes` / `movebox_cover_hole` | 0x062B8B / 0x06293E / 0x060BD3 | critters in the goal holes: set-up / pop out at random / sent back in (sfx 0x43) |
| [0x17BF] | RAM | play sub-state (bits 0–1), level index (bits 2–9), screen (high bits) |
| [0x17BB] / [0x17C4] / [0x17C5] / [0x17C6] | RAM | step ring / its size / count (STEP) / write index |

## Open questions

- How many levels can SELECT LEVEL reach at first (are later ones locked)? Does solving a level
  move on automatically?
