# Link Water Pipe (LINK WATER PIPE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 237 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Mini Game → PUZZLE, entry 21 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 237` |

A pipe-rotating puzzle: a field of pipe pieces (bends, straights, tees) lies between a valve
inlet at the top left and an outlet pipe above a duckling at the bottom; A turns the piece under
the cursor *(observed)*. The aim is presumably to turn the pieces until water can flow from the
valve to the outlet *(inferred)*. Program 0x23 also runs [Classic Tangram](238-classic-tangram.md),
[Trampoline](253-trampoline.md), [Fishing](254-fishing.md), [Spring Mice](235-spring-mice.md),
[Rope Skipping](236-rope-skipping.md), [Brain Age Test](239-brain-age-test.md),
[Flag Match](242-flag-match.md), Block Construction, Fruit Family and Wonderful Pompon.

Code entry points *(code, bank 2)*:

- `main` case 237 at 0x080300 calls **`linkwaterpipe_main` (0x053D35)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 1 (call at 0x080309).
- The twin case 337 at 0x08030E reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- A "level 1" plaque appears over the board. HUD on wooden plates: **level 1** and **Score 0**.
- The board is a tiled pool in a riveted steel frame. A grey valve wheel sits on a vertical pipe
  at the top left; an outlet pipe comes down at the bottom left, where a yellow duckling walks to
  and fro along the bottom ledge. Two red-and-white lifebuoys at the bottom right (lives?
  *(inferred)*).
- Level 1's pieces fill roughly the left half of the pool; the right half is empty.
- The cursor is a white glove with four small corner marks (blinking red and white) around the
  current cell. A turned the piece under it by a quarter turn.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the cursor one cell *(observed)* |
| A | rotate the piece under the cursor *(observed)* |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

level n → play *(observed)*. A completed pipe, a time limit and the lifebuoys' use were not seen.

## Graphics

*(observed)* Shiny grey ribbed pipes, a teal tiled pool with a blurred underwater look, steel
frame with rivets, a cartoon duckling; brown wooden HUD plates with green digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 49–63 sample starts per 300 frames, 16
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 1-frame wait *(code)*.

### Code map

*(code, bank 2)* Only the handler `linkwaterpipe_main` (0x053D35) is named so far; the symbol file has no routine
or RAM notes for this game yet.

## Open questions

- Is there a time limit (the duckling might be a timer)? What do the lifebuoys count? Does the
  water run on its own or after a button press?
