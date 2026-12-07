# Brick Blaster (BRICK BLASTER)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 50 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → RELAX, entry 6 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 50` |

A bat-and-ball brick game: a paddle at the bottom bounces a ball into a wall of bricks. This is
the Breakout formula (checked with a web search:
[Wikipedia, "Breakout (video game)"](https://en.wikipedia.org/wiki/Breakout_(video_game))); no
link between the two was checked. Program 0x11 also runs [Gather Eggs](052-gather-eggs.md),
[Pair Match](043-pair-match.md), [Forest Adventure](251-forest-adventure.md),
[Paper Planes](261-paper-planes.md) and other Mini Games; Super Brick (catalog 223, program 0x41)
is a separate brick game.

Code entry points *(code, bank 1)*: case 50 of the program's main switch, at 0x0C3AAE, calls
**`brickblaster_main` (0x065EE7)**, then the frame wait with argument 2 (call at 0x0C3AB7).

## Gameplay

*(observed)*

- HUD: **STAGE 01** and **LIFE 03** at the left, **SCORE** at the right. The playfield is a
  narrow well framed by metal pipes, over a night-time castle scene.
- Stage 1's wall is a lens-shaped block of pink, light-blue, red and green bricks.
- The ball starts resting on the paddle and is launched with A (with no input after the start the
  ball stayed on the paddle). Each brick hit gave **50** points.
- Hit bricks sometimes release falling capsules: one marked "F", one marked "M", and plain purple
  and green ones (power-ups *(inferred)*; none was caught, so their effects were not seen).
- A lost ball costs one LIFE; at LIFE 00 "GAME OVER" appeared (score 200, about frame 1 000) and
  the game went back to the main menu (log: frame 1 116).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the paddle *(observed)* |
| A | launch the ball *(observed)* |
| B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play → GAME OVER → main menu *(observed)*. Stage clear was not reached.

## Graphics

*(observed)* Glossy bevelled bricks, a metallic paddle with a red centre, chrome pipe walls, a dark
blue castle with lit windows behind, and blue/white gradient HUD lettering.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 160–210 sample starts per 500 frames during play, 17
distinct waves in the idle run.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- Score 50 per brick on stage 1 *(observed)*.

## Open questions

- What the F, M and plain capsules do; how many stages there are and their layouts.
