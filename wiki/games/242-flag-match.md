# Flag Match

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 242 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Mini Game → SPORT, entry 13 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 242` |

A territory game on a 10 × 10 grid of paving tiles in a jungle clearing: the player (P1) and a
computer kid (CPU) race to cover tiles with their own flags before time runs out, while wild
animals charge across the field *(observed)*.

Program 0x23 is shared with 10 other games: [Spring Mice](235-spring-mice.md), [Rope Skipping](236-rope-skipping.md), Link Water Pipe, Classic Tangram, [Brain Age Test](239-brain-age-test.md), Block Construction, Fruit Family, Wonderful Pompon, [Trampoline](253-trampoline.md), [Fishing](254-fishing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 242 at 0x08036E calls **`flagmatch_main` (0x04550D)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 1: game logic runs every frame.
- The twin case 342 at 0x08037C runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **STAGE 1** and **SCORE 0000** at the top; **P1** with a flag count at the bottom left,
  **CPU** with its count at the bottom right, and a **TIME** bar along the bottom that empties.
- The player's kid starts at the top left corner, the computer's kid (dark hair, green shirt) at
  the bottom. Every tile the computer kid walks over gets a blue flag, and its count rises (04 at
  frame 100, 52 at frame 1100, 99 at frame 2200).
- The player's count rose to 01 at frame 330 in two runs, and moved between 00 and 04 in the
  generic run: flags can be taken back by the other side *(inferred from the falling count)*.
  The player's flags are red *(observed, a red flag at the top left)*.
- A wild boar runs along the rows and a brown bear wanders the grid; contact with them was not
  isolated.
- The time-out and the stage result were not reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to use an item, and says that each grid square a player
steps on gets that player's flag, the side with more flags when the countdown ends wins, and items
can change the result.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move one tile per press *(observed: four Right taps and three Down taps moved the kid four tiles right and three down; holding a direction did not move him)* |
| A | use an item *(from the Denver overview; no item was held in the tests)*. In code A (key code 6) draws sprite 0x62 and plays sound 0x45 *(code, `flagmatch_read_input` 0x046169)*; whether that needs an item was not traced |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*.

From the code *(bank 2)*: when the time [0x1619] runs out, the player's flags [0x1639] are compared
with the computer's [0x163A]. More flags win (sound 12, state 9, then the tally); otherwise the
player loses (sound 15, state 8: message, then back to the menu) — a tie counts as a loss
(`flagmatch_check_time_up` 0x047A40). The tally (state 6) adds the player's flag count to SCORE
[0x1643] and moves to the next stage from a stage list ([0x1603]/[0x1604]); state 7 is a final
message after the last stage (`flagmatch_stage_tally` 0x047AB5, `flagmatch_msg_all_clear_then_exit`
0x047D26). States seen in code: 0 stage set-up, 5 play/time count, 6 tally, 7 all clear, 8 lose,
9 win.

## Graphics

*(observed)* A square of light brown paving tiles on a sandy clearing framed by jungle leaves;
small sprites for the two kids, the flags and the animals.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 52–94 sample starts per 300 frames to frame 2400. Most
started waves: 0x150DD1, 0x12C713, 0x13D3D7.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08). State 3 of the game's switch on [0x1601] is never stored, but its
routine (`sub_046151`, bank 2) is also called directly from 0x04796E, so it runs anyway
*(code; a RAM watch showed 0 → 1 → 2 → 4)*. It is not unused.

## Notes for ports

- Logic every frame (wait argument 1).
- Movement reacts to new presses only (no auto-repeat seen). Each press moves the kid one
  16-pixel tile, clamped to the grid *(code)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `flagmatch_main` | 0x04550D | per-frame handler |
| `flagmatch_stage_setup` | 0x0455E4 | state 0: HUD and grid |
| `flagmatch_read_input` | 0x046169 | D-pad step, A |
| `flagmatch_check_time_up` | 0x047A40 | time count, flag comparison |
| `flagmatch_stage_tally` | 0x047AB5 | state 6: score, next stage |
| `flagmatch_msg_lose_then_exit` | 0x047CE9 | state 8 |
| [0x1601] | RAM | state |
| [0x1603]/[0x1604] | RAM | stage indices |
| [0x1619] | RAM | time left |
| [0x161C]/[0x161D] | RAM | player kid y/x |
| [0x1639] / [0x163A] | RAM | player's / computer's flags |
| [0x1643] | RAM | score (sum of the player's flags over stages) |

## Open questions

- Why the player's count stayed so low while the kid was moving (is a flag planted only on some
  tiles, or does it take time?).
- What the animals do. (SCORE is the sum of the player's flag counts at each won stage *(code)*.)
