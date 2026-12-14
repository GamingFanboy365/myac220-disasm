# Shape Switcher (SHAPE SWITCHER)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 90 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → PUZZLE, entry 16 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 90` |

A timed maze: a green ball is steered along stone corridors past special tiles towards a heart at
the right edge, within 30 seconds *(observed: layout and timer; the goal was not reached)*. The
name and the shape-marked tiles suggest that the ball changes shape on some tiles and that gates
let only one shape through *(inferred)*. Program 0x13 also runs
[Maze Of Doors](092-maze-of-doors.md), [Crossing](084-crossing.md), [Soda Pop](088-soda-pop.md),
[Follow Me](095-follow-me.md), [On Fire](096-on-fire.md),
[Color Bead Loops](087-color-bead-loops.md), [Magnet Boy](099-magnet-boy.md),
[Climbing Expert](094-climbing-expert.md), [Jack Adventure](097-jack-adventure.md),
[Table Football](085-table-football.md), [Archery](086-archery.md),
[Crazy Push](091-crazy-push.md) and Spin Match.

Code entry points *(code, bank 1)*:

- `main` case 90 at 0x0C3CB1 calls **`shapeswitcher_main` (0x0BFC0E)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` (0x0CB886) with argument 2 (call at 0x0C3CBA).
- The twin case 190 at 0x0C3CBF reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- A maze of light-grey stone tiles on a dark teal grid, in a sci-fi frame. HUD at the right:
  **LEVEL 01**, **SCORE 0000**, **TIME 00:30** counting down at about real time.
- On level 1: the green glossy ball at the left; a red hourglass tile; a pale downward-pointing
  triangle tile; a small yellow-and-green gate in the left corridor; a yellow tile with a red
  right-pointing arrow; and a heart drawn in a rainbow outline at the right edge.
- The D-pad moves the ball along the corridors (it does not move into the dark cells). Moving the
  ball down through the gate gave **SCORE 0015**.
- When TIME reached 00:00, green **GAME OVER** letters appeared (about frame 2 000 of the generic
  run).
- *(code, bank 1)* Each D-pad key sets the ball's velocity ([0x1621]/[0x1622]) within the field
  (y 0x0F–0xD1) (`shapeswitcher_read_input` 0x0BBA72); the ball then moves by that velocity, and
  each maze cell, with the ball's distance from it, is passed to five cell handlers
  (`shapeswitcher_check_tiles` 0x0BB80A). The maze is 99 cells, 11 per row, each **0x17 (23)
  pixels square** from (0x11, 0x15) *(code, tenth pass; earlier passes read "11-pixel cells",
  but 11 is the number of cells in a row)*. *(observed)* In the level 1 screenshot the 11 columns
  span about 253 pixels, 23 each. The clock counts 30 game frames per second
  (`shapeswitcher_update_timer` 0x0BF762), which is real time at the 2-frame wait and matches the
  observed timer.
- *(code, tenth pass)* **The cell handlers:**
  - Colour tiles (cells 2–4) give the ball one of three colours, shape tiles (cells 5–7) one of
    three shapes (sfx 0x5E); the first visit of each such tile scores 10
    (`shapeswitcher_cell_colour` 0x0BB33C, `shapeswitcher_cell_shape` 0x0BB408).
  - Gates (cells 10–39, 30 kinds) open for a ball of the right shape, the right colour, or both;
    the first opening of a gate scores 15 (sfx 0x81), and a gate closes again after the ball has
    left it (`shapeswitcher_cell_gate` 0x0BB5A2, `shapeswitcher_gate_open` 0x0BB4D8). This fits
    the observed SCORE 0015 after the first gate.
  - A wall or a closed gate next to the ball stops a D-pad key toward it
    (`shapeswitcher_cell_wall` 0x0BB1C2).
  - On the goal cell, with time left, the ball stops (sfx 0x13) and the score gets a bonus of
    (start time − time left) × 10 (`shapeswitcher_cell_goal` 0x0BB0FF). As written, the slower
    run gets the bigger bonus.
- *(code, tenth pass)* **13 levels**; TIME starts at 30 seconds on level 1 and 60 on levels 2–13
  (table 0xCB5E, `shapeswitcher_level_start` 0x0BFB51). After the goal effect, message 0x65 is shown, or 0x66 after level 13
  (`shapeswitcher_ball_effect` 0x0BB9E7).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the ball *(observed)* |
| A, B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play → GAME OVER at time-out *(observed)*. Reaching the heart was not achieved.

## Graphics

*(observed)* Cool teal-and-grey palette, a glossy 3D-looking ball, glowing cyan HUD capsules with
yellow digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 63–87 sample starts per 300 frames, 20
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*; the 30-second timer still ran at real speed *(observed)*.

### Code map

*(code, bank 1)* `shapeswitcher_main` (0x0BFC0E) is the per-frame handler;
`shapeswitcher_init` (0x0BF46B) runs on entry (music 0x1A); `shapeswitcher_play` (0x0BFBFE) is
state 0 of [0x1601] (state 1 leaves to the menu); `shapeswitcher_do_pending_fade` (0x0BF522) runs
the fade request in [0x1600] (90 in, 91 out).

| Routine or RAM | Address | Role |
|---|---|---|
| `shapeswitcher_update_ball` | 0x0BBB5C | input, tile handlers, position += velocity |
| `shapeswitcher_read_input` | 0x0BBA72 | D-pad → ball velocity |
| `shapeswitcher_check_tiles` | 0x0BB80A | 99 cells of 23 px, 11 per row → five handlers |
| `shapeswitcher_cell_goal` / `_cell_colour` / `_cell_shape` / `_cell_gate` / `_cell_wall` | 0x0BB0FF / 0x0BB33C / 0x0BB408 / 0x0BB5A2 / 0x0BB1C2 | goal bonus / colour tiles 2–4 / shape tiles 5–7 / 30 gate kinds / walls stop the ball |
| `shapeswitcher_draw_ball` | 0x0BB977 | the ball (sprite sets 0xBB, 0xB3) |
| `shapeswitcher_draw_level` / `_draw_score` / `_draw_time` | 0x0BF57B / 0x0BF5B9 / 0x0BF6C7 | LEVEL, SCORE, TIME MM:SS |
| `shapeswitcher_update_timer` | 0x0BF762 | 30 frames, then seconds − 1 |
| [0x161B] / [0x161C] | RAM | ball x / y |
| [0x1604] / [0x1609] / [0x1602] | RAM | score / level / seconds |

## Open questions

- Which of the observed tiles (hourglass, triangle, arrow) are colour, shape or gate cells, and
  what follows GAME OVER. (Answered: the ball takes shapes and colours from tiles, gates need a
  shape, a colour or both *(code, tenth pass)*.)
