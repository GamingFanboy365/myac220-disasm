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
  determined (it did not change after the wrong answer).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the pointer over the number tiles *(inferred; the pointer was seen only on "1" before A)* |
| A | give the answer under the pointer *(observed)* |
| B | no effect seen *(observed)* |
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

*(code, bank 2)* Only the handler `brainagetest_main` (0x05D568) is named so far; the symbol file has no routine
or RAM notes for this game yet.

## Open questions

- What does a right answer give, how many tests are there, and is there a final score or "age"?
- Does the number of moves grow from test to test?
