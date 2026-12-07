# Gather Eggs (GATHER EGGS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 52 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → VENTURE, entry 3 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 52` |

A catching game: three hens on a perch drop eggs and the player catches them before they hit the
floor. Program 0x11 also runs [Pair Match](043-pair-match.md),
[Brick Blaster](050-brick-blaster.md), [Forest Adventure](251-forest-adventure.md),
[Paper Planes](261-paper-planes.md), Jumping Mary, Elvish Boy, Herculean Guy, Rally, GT Racing and
Japanese Sumo.

Code entry points *(code, bank 1)*: the program's main switch calls **`gathereggs_main`
(0x0939D0)** for case 52 at 0x0C3AC4, then the frame wait with argument 1 (call at 0x0C3ACD).

## Gameplay

*(observed)*

- "LEVEL 1" banner. Three white hens sit on a pole across the top of a wooden barn. Eggs drop
  from under them, one at a time.
- The player is an orange cartoon animal holding a green cloth, on the straw floor. A slanted
  plank on the back wall and a rock at bottom right are part of the scenery.
- A caught egg is worth 100 points (SCORE 0 → 100). Three hearts at bottom right turn from red to
  blue, half a heart at a time, as eggs are missed.
- When all hearts are blue: "GAME OVER", then the main menu carousel (frame 1 433 in the
  scripted run, 1 529 with no input after the start).
- With no input the catcher still caught one or two eggs (SCORE 200) that happened to fall where
  it stood.

Level 2 was not reached, so the score needed to clear a level is not known.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the catcher along the floor; a stretched, diving pose was seen while held *(observed)* |
| A, B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 1 → play → GAME OVER → main menu *(observed)*.

## Graphics

*(observed)* One full-screen barn interior (wood planks, a bundle of straw at left, red chilli
strings and a white cloth hanging at right). HUD: "LEVEL 1" top left, "SCORE" top right, hearts
bottom right.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 80–95 sample starts per 500 frames during play, 39
distinct waves in the 3 000-frame run *(observed)*: probably music and effects *(inferred)*.

## Unused content

None found.

## Notes for ports

- Frame wait argument 1 *(code)*.
- Score per egg 100 *(observed)*; loss of half a heart per missed egg *(inferred from the HUD)*.

## Open questions

- Score target per level, number of levels, and whether egg speed rises.
- Are there other falling objects (bad eggs, bonuses) in later levels?
