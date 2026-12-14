# Pass Maze Road (PASS MAZE ROAD)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 437 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → PUZZLE, entry 33 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 437` |

A maze puzzle with holes: a blue smiley ball leaves its niche at the bottom left and must reach a
blue swirl at the top right without falling into one of the dark holes on the field *(observed:
start, goal markers, falling into a hole)*. Program 0x52 also runs [Funny Face](433-funny-face.md),
[Happy Smile](434-happy-smile.md), [Return Capsule](440-return-capsule.md),
[Telescope Pole](441-telescope-pole.md), [Fly Through Flowers](431-fly-through-flowers.md),
[Full Moon Night](432-full-moon-night.md), [Monkey Brothers](436-monkey-brothers.md),
[Icecream](435-icecream.md), [Fish Killer](430-fish-killer.md), [Pinball](438-pinball.md),
[Polar Bear](439-polar-bear.md) and [Color Stone Loops](442-color-stone-loops.md).

Code entry points *(code, bank 5)*:

- `main` case 437 at 0x08FCED calls **`passmazeroad_main` (0x08E577)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08FCF6).
- The twin case 537 at 0x08FCFB reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- "Level 1" banner, then a very plain screen: a light-grey field between a band of blurred pastel
  tiles at the top and a red-and-purple striped band at the bottom. There is no score, timer or
  level number on screen.
- Level 1: the ball sits in a round niche in the bottom band at the left; the swirl sits in a niche
  in the top band at the right; five dark round holes lie on the field (two at upper left, two at
  right, one in between).
- The ball stays in its niche until Up is pressed (Right, Down and A before that did nothing).
  After that each press moves it.
- In the generic run the ball, after a Right press, ran into a hole near the top left: it turned to
  a sad face, **Try Again!** appeared, and "Level 1" started again.

### Rules

*(code, bank 5)*

- **16 levels** ([0x1602] 0–15). Phases [0x1603]: 1 level banner, 2 play, 3 the ball reaches the
  swirl, 5 level clear, 6 fell into a hole (Try Again!).
- In play a D-pad press starts a move ([0x1661]) that runs over several frames; the ball's row and
  column [0x1663]/[0x1664] step, and the board pieces are drawn in motion (`passmazeroad_update`
  0x08E462, `passmazeroad_draw_move` 0x0836A5, sfx 0x47). Keys are not read while a move runs.
- **The board** is 3 rows × 8 columns (0x1609, 24 words up to 0x1621). Only vertical moves change
  it: at the end of each Up or Down move the cells of the sliding table 0x1621 move one row up or
  down, wrapping round through a spare row (`passmazeroad_slide_cells` 0x08E13A); every marked cell
  of the toggle table 0x1639 flips between open and closed (`passmazeroad_toggle_cells` 0x08E275);
  and the board is rebuilt from its fixed holes plus both tables (`passmazeroad_merge_board`
  0x08E2F4). Left and Right moves leave the board as it is (`passmazeroad_update` 0x08E462).
- Ending a move on any cell the merged board marks (a fixed hole, a sliding cell, or a toggling cell
  in its marked state) is a fall: phase 6, Try Again! (0x08E55B in `passmazeroad_update`).
- Up from the top row at column 7 reaches the goal (phase 3: sfx 0x13, the ball goes into the
  swirl); landing on a hole cell gives phase 6.
- Phase 5 blinks the clear message; after the sixteenth level frames 1 and 2 are shown and the game
  exits (catalog + 100). Phase 6 plays sfx 0x48 and shows Try Again!. After 120 frames the next or
  the same level starts; A skips the wait (`passmazeroad_draw_result` 0x082CE4).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the ball (Up first, to leave the niche) *(observed)* |
| A | no visible effect in play *(observed)*; skips the clear or Try Again! message *(code, 0x08E462)* |
| B | not read *(code: `passmazeroad_read_input` 0x08E405 reads only A and the D-pad)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Level n → play → Try Again! → Level n *(observed)*. Play → swirl → clear → Level n + 1; after level 16 the exit *(code)*. Reaching the swirl was not achieved in the emulator.

## Graphics

*(observed)* Minimal: flat grey field, simple dark discs for holes, a glossy cyan ball with a
face, a swirl candy-like goal; the bands look like heavily scaled-down photographs.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* almost silent: only 5 sample starts in 2 400
frames, each at a game event (frames 1 001, 1 401, 1 601, 1 611, 2 101), no music. A static
call-graph search of the bank 5 disassembly finds no path from `passmazeroad_main` to
`sound_play_music` (0x08CBF2), while Funny Face, Happy Smile, Telescope Pole, Button Jumper and
Cylinders do reach it *(code; indirect calls not followed)*. So the lack of music is probably the
game's own design, not an emulator fault *(inferred)*.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*. No background music *(observed, see Sound)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `passmazeroad_main` | 0x08E577 | per-frame handler |
| `passmazeroad_init` | 0x08E079 | on entry: video, RAM clear, set-up (`passmazeroad_screen_setup` 0x08DEDC, `passmazeroad_load_level` 0x08DF57), start values 0x1602/0x1603 and 0x1651–0x1664 |
| `passmazeroad_load_level` | 0x08DF57 | fills the board tables 0x1609, 0x1621, 0x1639 for the level |
| `passmazeroad_read_input` | 0x08E405 | key code [0x1667]: 0x41 A, and in play 0x25–0x28 for the D-pad |
| `passmazeroad_update` | 0x08E462 | moves, goal and hole tests |
| `passmazeroad_slide_cells` / `passmazeroad_toggle_cells` / `passmazeroad_merge_board` | 0x08E13A / 0x08E275 / 0x08E2F4 | after a vertical move: slide, flip, rebuild the board |
| `passmazeroad_draw_goal` | 0x083748 | phase 3: into the swirl |
| `passmazeroad_draw_level_banner` | 0x082BCA | phase 1: "Level" and the number |
| `passmazeroad_draw_result` | 0x082CE4 | phases 5 and 6 |
| [0x1602] | RAM | level 0–15 |
| [0x1603] | RAM | phase |
| 0x1609 | RAM | merged board, 3 rows of 8 |
| 0x1621 / 0x1631 | RAM | sliding cells / spare row for the wrap |
| 0x1639 | RAM | open/close cells (bit 0 flips) |
| [0x1663] / [0x1664] | RAM | ball row / column |

## Open questions

- Does the ball move one cell per press or roll until it stops? (The run into a hole after one
  press suggests rolling; the code steps the row/column over a move but the stop rule was not
  followed.) (Answered: 16 levels; 0x1621 holds the sliding cells and 0x1639 the open/close cells
*(code)*.)
