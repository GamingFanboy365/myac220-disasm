# Pinball (PINBALL)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 438 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → RELAX, entry 23 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 438` |

A one-screen pinball table set in a fenced garden, with dogs, balloons and other targets.
Program 0x52 also runs [Fish Killer](430-fish-killer.md), [Icecream](435-icecream.md),
[Polar Bear](439-polar-bear.md), [Color Stone Loops](442-color-stone-loops.md) and other Mini
Games.

Code entry points *(code, bank 5)*: case 438 of the program's main switch, at 0x08FD03, calls
**`pinball_main` (0x027E5E)**, then the frame wait with argument 2 (call at 0x08FD0C).

## Gameplay

*(observed)*

- HUD: a five-digit score at top left (shown as 00'000) and a heart with **05** at top right
  (balls left *(inferred)*).
- The table is a round lawn inside a wooden fence, seen from above at an angle. Two blue flippers
  sit at the bottom. Targets: a blue vase with a plant at the top centre, two hanging shovels
  (or spade-shaped kickers) at the top left and right, a blue and a pink balloon, a red star, and
  two or three Pomeranian dogs that walk about the lawn.
- A large white number ("1", then "3") was shown over the vase at the start; its meaning was not
  determined.
- The ball is a small purple marble. Hitting targets scored **+10** and **+20** (shown at the hit).
  A ball lost past the flippers costs one heart.
- With no input the balls drained one after another (05 → 00, score 220) and the game returned
  to the main menu (log: frame 1 850); with flipper presses it lasted until frame 2 364. No
  game-over text was caught at the dump interval used.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | probably the left and right flippers *(inferred: a flipper was seen raised during the scripted presses)* |
| A, B, Up, Down | not determined (one may launch or nudge) |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play → (balls gone) → main menu *(observed)*.

## Graphics

*(observed)* A bright garden: trees behind a dark wooden picket fence, a green lawn, cartoon dogs,
balloons, and pink outlined score digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 250–330 sample starts per 500 frames during play.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

## Open questions

- The exact flipper and launch keys, target values, and what the big number at the start means.
