# Color Stone (COLOR STONE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 26 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | Mini Game → PUZZLE, entry 3 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 26` |

A sliding-block puzzle: every magenta block on the board moves one cell at the same time with
each D-pad press. Blocks stopped by a wall stay put while the others keep going, so the player
uses the walls to herd the blocks together until they form one piece *(observed)*. Program
0x03 also runs [Baseball](011-baseball.md), [Table Tennis](022-table-tennis.md),
[Bowling](021-bowling.md), [Darts](027-darts.md), [Basketball](028-basketball.md),
[Gobang](035-gobang.md), [Super Memory](016-super-memory.md), Sub Warfare and Up Stairs.

Code entry points *(code, bank 0)*: the menu's screen dispatcher sends screen 26 to 0x0A17C9,
which calls **`colorstone_main` (0x0A5AB7)**, then the battery icon routine, sets 0x1FEE, and
calls the frame wait 0x0A6E50 with argument 1 (call at 0x0A17D2).

## Gameplay

*(observed)*

- "STAGE 01" banner. The board is a red-framed grid over a tree picture; grey stone cells mark
  the walls (on stage 1 a plain square ring). Stage 1 has four single magenta blocks in a loose
  square.
- HUD on the left: **STAGE 01**, a 4 × 5 panel of 20 grey stone icons, **TIME 00:00:00**
  counting up, **MOVE 00000**.
- Each press moves all blocks one cell and adds 1 to MOVE. Holding a direction repeats.
- Holding Right pushed the right-hand pair against the wall; the left pair kept moving until it
  touched them, flashed as outlines and from then on was drawn joined to them. Holding Up then
  stacked the two pairs into a 2 × 2 square: **STAGE CLEARED** (10 moves, 3 seconds). The first
  icon of the 20-icon panel turned pink, and stage 2 started with a new wall layout (four
  vertical wall strips with blocks between them). The 20 icons are the stage count: after each
  cleared stage the stage's icon is animated (sfx 0x0E), and **after stage 20** a final banner
  shows, the stage goes back to 1 and the game fades out and returns to the menu
  (`colorstone_mark_stage_icon` 0x04BD68, `colorstone_draw_all_cleared` 0x04BE8D) *(code, bank 0,
  fourth pass)*.
- *(code)* One cell is 12 pixels; a move steps every free block one cell in the pressed direction
  (`colorstone_step_blocks` 0x04A928), then MOVE goes up by one and the layout is rebuilt
  (`colorstone_end_move` 0x04C1D2). TIME hh:mm:ss counts up to 99 hours
  (`colorstone_clock_tick` 0x04BD27). The RESTART box restarts the stage on YES and just closes on
  NO (`colorstone_restart_input` 0x04C0B2).
- *(code, bank 0, ninth pass)* **The stage goal is "one piece per colour".** After each step,
  groups of the same colour whose blocks now touch merge into one, with sfx 0xA2
  (`colorstone_join_touching_groups` 0x04AAD3). When nothing is moving and every colour on the
  board forms a single group, the stage is cleared (`colorstone_check_stage_cleared` 0x04BEF5);
  no particular shape is needed. This fits the stage 1 clear seen above, where the four magenta
  blocks became one 2 × 2 square.
- *(code, ninth pass)* **Stage layouts are partly random.** Stage 1 always uses layout 1. After
  that the stages go in pairs; each pair picks at random from its own group of three or four
  layouts, and the second stage of a pair never repeats the first (`colorstone_pick_layout`
  0x048904, switch table 0xE7F2).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move all blocks one cell; hold to repeat *(observed)* |
| A | opens **RESTART?** YES / NO; Left/Right choose, A confirms; YES restarts the stage *(observed)* |
| B | moved the blocks back down one cell after an Up move and counted as a move (an undo?) *(observed once; meaning not determined)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

STAGE nn banner → play → STAGE CLEARED → next stage *(observed for stage 1 → 2)*; after stage 20
a final banner and the menu *(code)*. No failure state was seen; the clock only counts up. In code
[0x1604] is the screen: 0 stage banner, 1 play, 2 RESTART box, 3 stage cleared, 4 stage icon, 5
all stages done (table 0xE817).

## Graphics

*(observed)* Bright cartoon style: an orange HUD panel with a riveted look, a blue oval clock
with magenta digits, a green move counter; glossy magenta blocks.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 55–69 sample starts per 300 frames through
the run, 15 distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 1-frame wait in the menu bank *(code)*.
- When blocks are joined they move as a unit; the join check must run after all blocks have
  moved (*inferred* from the hold-Right sequence).

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `colorstone_main` | 0x0A5AB7 | per-frame handler (screen 26) |
| `colorstone_init` / `colorstone_init_vars` | 0x0A5A54 / 0x0A5949 | state words 0x1600–0x1606 and 0x182F cleared, [0x1838] = 0x32/0x3C, metasprites |
| `colorstone_update` | 0x04B37E | every frame while [0x1603] == 0, state machine on [0x1604] and [0x160A] |
| [0x1603] | RAM | 0 while the game runs |
| [0x1604], [0x160A] | RAM | screen (0–5) / move direction 1–4 |
| [0x1606] / [0x1607] | RAM | stage 1–20 / moves |
| `colorstone_step_blocks` / `colorstone_end_move` | 0x04A928 / 0x04C1D2 | move free blocks 12 px; MOVE + 1 |
| `colorstone_restart_input` | 0x04C0B2 | RESTART? YES/NO |
| `colorstone_mark_stage_icon` / `colorstone_draw_all_cleared` | 0x04BD68 / 0x04BE8D | stage icon; after stage 20 final banner and exit |
| `colorstone_clock_tick` | 0x04BD27 | clock up to 99 h |
| `colorstone_join_touching_groups` | 0x04AAD3 | merges touching groups of one colour (sfx 0xA2) |
| `colorstone_check_stage_cleared` | 0x04BEF5 | every colour one group → STAGE CLEARED |
| `colorstone_pick_layout` | 0x048904 | layout [0x1605] for the stage: 1 first, then random per stage pair |

## Open questions

- Exact meaning of B (no B handling was named in the fourth pass). (Answered: 20 stages, then
  the game ends *(code)*; the target is one group per colour, not a given shape *(code, ninth
  pass)*.)
