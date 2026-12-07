# Air Defense (AIR DEFENSE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 420 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → RELAX, entry 19 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 420` |

A ground-cannon shooter: a red gun turret moves along a road at the bottom and fires upward at
red octopus-like creatures dropping from the sky. Program 0x51 also runs
[Bubble Shooter](423-bubble-shooter.md), [Colorful Box](425-colorful-box.md) and Button Jumper,
Earn Stars, Cylinders, Dudu Rush, Earth Shaker, Balance Ball and Balloon Archer.

Code entry points *(code, bank 5)*: case 420 of the program's main switch, at 0x08FB71, calls
**`airdefense_main` (0x09558B)**, then the frame wait with argument 2 (call at 0x08FB7A).

## Gameplay

*(observed)*

- HUD: a row of four red diamonds in a blue frame at top left (lives or shield *(inferred)*) and
  **Score 0000** at top right.
- The scene is a dark street at dusk: purple sky, a chain-link fence, a pile of bricks, a
  graveyard silhouette and smoke behind, a road with yellow lane marks at the bottom.
- Red creatures with skull faces float down from the top, some carried by parachute-like
  canopies; small red figures were also seen landing on the road and walking (frames 1 500 and
  2 000), and a red bomb or capsule falling.
- Hits scored about 20 points each (0 → 20 → 40 → 61 → 82 → 103 ...; the odd values suggest
  some hits are worth 21 *(observed values; the rule not determined)*). SCORE reached 182 in
  3 000 frames.
- The four diamonds did not change in 3 000 frames, so what costs a life was not seen.
- A run without any A press (only Right and Left holds) kept SCORE at 0000 for 700 frames, while
  the run whose only input was six A taps at the start had 0040 by frame 500. So A fires, by hand
  *(observed)*.
- "WAVE 01" is shown at the start; later waves were not identified in the dumps.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the turret *(observed)* |
| A | fire *(observed)* |
| B, Up, Down | not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

WAVE 01 → play *(observed)*. No game-over screen was seen.

## Graphics

*(observed)* A gloomy painted backdrop in purple and blue, a chunky red turret with a grey
barrel, small red enemy sprites, and a green/yellow score font.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 100–165 sample starts per 500 frames through the run.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

## Open questions

- What the diamonds count, the enemies that land on the road, and the length of a wave.
