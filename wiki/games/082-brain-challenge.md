# Brain Challenge (BRAIN CHALLENGE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 82 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → PUZZLE, entry 15 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 82` |

A quick arithmetic puzzle: on a 3 × 3 grid of numbers, walk a route from the highlighted
number where each step adds a fixed amount *(observed)*. The run showed only a round titled
**MATH**; whether other kinds of round follow was not determined. Program 0x12 also runs
[Pocket Change](080-pocket-change.md), [Big Shot Checker](064-big-shot-checker.md),
[Sea Fight](067-sea-fight.md), [Robot War](056-robot-war.md), [West Cowboy](061-west-cowboy.md),
[Cups Changing](058-cups-changing.md), [Polar Slot Machine](081-polar-slot-machine.md) and other
Mini Games.

Code entry points *(code, bank 1)*:

- `main` case 82 at 0x0C3C11 calls **`brainchallenge_main` (0x09D304)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` (0x0CB886) with argument 2 (call at 0x0C3C1A).
- The twin case 182 at 0x0C3C1F reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- A title card **MATH** on a blue swirl background, then the puzzle screen: a black clock at
  top left starting at **1:00** and counting down at about real time, **MATH** at top right.
- The task line reads **Calculate the route +6** (the step changes per puzzle: +6, +1, +2 were
  seen). Below, nine number tiles; the current tile is gold, with small yellow arrows towards
  its neighbours.
- First puzzle: from 16, Down to 22, Down to 28, Left to 34, Up to 40 (each +6). After the fifth
  number a new puzzle appeared (+1, starting at 81).
- A step to a tile that is not current + step (82 → 85 on a +1 puzzle; 12 → 12 on a +2 puzzle)
  ended the puzzle at once and a new one appeared. No score, right/wrong mark or life counter
  was seen.

## Controls

| Button | Action |
|--------|--------|
| D-pad | step to the neighbouring tile *(observed)* |
| A, B | no effect seen *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

MATH title → puzzles until the clock runs out *(inferred)*. The end of the minute and any
result screen were not reached (0:31 left when the generic run paused).

## Graphics

*(observed)* Glossy light-blue tiles with white digits on a blue abstract background (curves and
a stylised DNA-like ribbon); italic white headings.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 53–59 sample starts per 300 frames, 14
distinct waves; none while the pause box was up.

## Unused content

None found; not searched.

## Notes for ports

- 2-frame wait *(code)*; clock at about real time *(observed)*.

## Open questions

- Is a wrong step counted against the player? Are there categories other than MATH (the name
  "Brain Challenge" and the title card suggest several)? What ends the round?
