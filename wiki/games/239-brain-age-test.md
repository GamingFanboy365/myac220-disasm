# Brain Age Test (BRAIN AGE TEST)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 239 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Mini Game → VENTURE, entry 13 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 239` |

A counting test: a few chipmunks are covered by a mushroom house, others run in and out, and the
player must say how many are inside at the end. Program 0x23 also runs the carousel's
[Trampoline](253-trampoline.md) and [Fishing](254-fishing.md) and the Mini Games Link Water Pipe,
Classic Tangram, Spring Mice, Rope Skipping, Block Construction, Fruit Family, Wonderful Pompon
and Flag Match.

Code entry points *(code, bank 2)*: case 239 of the program's main switch, at 0x08032C, calls
**`brainagetest_main` (0x05D568)**, then the frame wait with argument 1 (call at 0x080335).

## Gameplay

*(observed)*

- "TEST 01", then a group of chipmunks on the grass (four in the first test: three in a row and one
  on top), then "START!".
- A big red-spotted mushroom house drops from the sky over the group. Single chipmunks then run in
  from the left or right edge into the house, or out of it and off screen, one after another.
- Then a pad of nine wooden number tiles **1–9** appears over the house with a white glove
  pointer on "1". The player picks a number with the pointer.
- The house lifts off to show the chipmunks inside. A wrong answer shows a large red **X**; the
  game then went straight on to "TEST 02" with a new group (the scripted run answered "1", which was
  wrong).
- With no input the number pad stayed on screen for the rest of the 3 000-frame run: there is no
  answer time limit.
- A string of yellow heart-shaped lights hangs across the top; whether it counts anything was not
  determined (it did not change after the wrong answer). In code the lights are drawn once with
  the screen (`brainagetest_draw_screen` 0x05D626) and no routine found changes them, so they are
  probably decoration *(inferred)*.

### Rules *(code, bank 2, eighth pass)*

- **9 tests.** Each starts with 1–8 chipmunks (random) (`brainagetest_test_banner` 0x05D767).
  The moves come in rounds from a table per test (0xD303: rounds and the largest group); each round
  sends 1 or more in and out while keeping someone in the house (`brainagetest_next_round`
  0x05DE5C). If more than 9 are left after the rounds, extra rounds take some out
  (`brainagetest_extra_round` 0x05DF1B).
- **Score.** A right answer (sfx 0x50) adds a weight: tests 1–3 count their number, tests 4–9
  their number + 1, so the most is 51; a wrong answer (sfx 0x51) shows the red X and adds nothing
  (`brainagetest_reveal` 0x05E554).
- **Result.** After test 9 (sfx 0x52) a result board rises with the **brain age = 80 − score**, so
  29 at best and 80 at worst (`brainagetest_draw_result` 0x05EA29). A plays again from test 1;
  B leaves to the menu (`brainagetest_result_input` 0x05ECE7).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the pointer over the number tiles: Up/Down switch between the rows 1–4 and 5–9, Left/Right move along a row and wrap, sfx 0 *(code, `brainagetest_answer_input` 0x05E20C)* |
| A | give the answer under the pointer *(observed)* |
| B | no effect seen in play *(observed)*; on the result board, leave to the menu *(code)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

TEST nn → START! → hiding and moving → number pad → reveal (red X for wrong) → next test
*(observed)*. How many tests there are and the final result screen (perhaps a "brain age") were not
reached.

## Graphics

*(observed)* A sunny meadow with a large tree, flowers and mushrooms, a wooden sign at left and an
arrow sign at right; the mushroom house with a door and two windows; cartoon chipmunks; chunky
wooden number tiles with blue digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 70–110 sample starts per 500 frames through the whole
3 000-frame run, with or without input; no sound stop seen.

## Unused content

None found.

## Notes for ports

- Frame wait argument 1 *(code)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `brainagetest_main` | 0x05D568 | per-frame handler; state [0x1608] 0 next test … 6 result |
| `brainagetest_test_banner` | 0x05D767 | TEST nn; chipmunk count, weight; result after test 9 |
| `brainagetest_next_round` / `brainagetest_extra_round` | 0x05DE5C / 0x05DF1B | in / out counts per round |
| `brainagetest_answer_input` / `brainagetest_reveal` | 0x05E20C / 0x05E554 | number pad / right or wrong, score |
| `brainagetest_draw_result` / `brainagetest_result_input` | 0x05EA29 / 0x05ECE7 | brain age 80 − score / A again, B exit |
| [0x160D] / [0x160F] / [0x1610] / [0x1606] | RAM | test 1–9 / weight / score / chipmunks in the house |

Earlier note: only the handler `brainagetest_main` (0x05D568) had been named; the symbol file had no routine
or RAM notes for this game yet.

## Open questions

- (Answered: 9 tests, a weighted score and a brain age of 80 − score; the moves per test come from
  a table *(code)*.)
