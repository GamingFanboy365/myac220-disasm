# Find Fault (FIND FAULT)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 38 |
| Program ID | 0x01 (the menu program itself) |
| Flash bank | 0 |
| Menu path | Mini Game → RELAX, entry 4 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 38` |

A spot-the-difference game: two nearly identical pictures are shown side by side and the player
points at the changes (the puzzle type was checked with a web search:
[Wikipedia, "Spot the difference"](https://en.wikipedia.org/wiki/Spot-the-difference)). Like
[Black Jack](039-black-jack.md), Mine and [Boxing](045-boxing.md), it runs inside the menu
program (program 0x01) without a bank switch.

Code entry points *(code, bank 0)*: the menu's screen dispatcher sends screen 38 to 0x0A1898,
which calls **`findfault_main` (0x0A134B)**, then the battery icon routine, then the frame wait
0x0A6E50 with argument 2 (call at 0x0A18A4).

## Gameplay

*(observed)*

- "LEVEL 01", then "START!". The two pictures are the two pages of an open book on a yellow
  background; the first level shows a red-roofed house with an arched window and white chimneys
  against a blue sky.
- HUD: **LEVEL 01** and **SCORE 00000** at top left, **LIVES 05** at top right; under the book a
  magnifying glass with **05** (probably hints *(inferred)*) and a long pink bar (a timer: it was
  slowly turning purple from the right over the 3 000-frame idle run *(observed)*).
- A pointer (a pink-tipped stylus) moves over the right-hand page. Pressing A where there is no
  difference costs a life: in the scripted run LIVES went 05 → 04 → 02 → 01 → 00 with A pressed on
  wrong spots, then **GAME OVER!**, then the main menu (log exit at frame 1 076).
- No difference was found in the runs, so the score for a find and the number of differences per
  picture were not seen.
- With no input, nothing was lost in 3 000 frames: the timer had not run out by then.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the pointer *(observed)* |
| A | mark the spot under the pointer *(observed: wrong spots cost a life)* |
| B | probably use a magnifier hint *(inferred; the count stayed 05 in the runs)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 01 → START! → play → GAME OVER! → main menu *(observed)*. Level clear and time-out were not
reached.

## Graphics

*(observed)* An open book with a grey border on a bright yellow background; painted scene
pictures; rainbow "LEVEL 01" / "START!" / "GAME OVER!" lettering.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 50–85 sample starts per 500 frames, 10 distinct waves
in the idle run.

## Unused content

None found.

## Notes for ports

- Runs in program 0x01; frame wait argument 2 *(code)*.
- A wrong mark costs one life *(observed)*.

## Open questions

- Differences per picture, points per find, the timer length, and the magnifier's effect.
- How many pictures there are.
