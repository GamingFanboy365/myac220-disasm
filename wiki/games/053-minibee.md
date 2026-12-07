# Minibee (MINIBEE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 53 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → RELAX, entry 7 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 53` |

A fixed shooter with insects: a formation of bees and ants hangs at the top, some break off and
dive, and the player's character at the bottom shoots upwards. The pattern (a formation whose
members dive at the player) is the one of Namco's Galaxian (checked with a web search:
[Wikipedia, "Galaxian"](https://en.wikipedia.org/wiki/Galaxian)); no link between the two was
checked. Program 0x21 also runs [Homeward Journey](031-homeward-journey.md),
[Cartoon Match](055-cartoon-match.md), [Pirate Landing](255-pirate-landing.md) and other Mini
Games.

Code entry points *(code, bank 2)*: case 53 of the program's main switch, at 0x080266, calls
**`minibee_main` (0x03B827)**, then the frame wait with argument 2 (call at 0x08026F).

## Gameplay

*(observed)*

- HUD: **LEVEL 01** at top left, **SCORE** at top right, and a lives icon with **× 3** at bottom
  left.
- The formation: a top row of purple bees and two rows of orange-and-blue ants with wings, ten
  across at the start.
- The player is a small character with a big blue helmet (or shell) riding on a yellow board,
  moving along the ground at the bottom. It fires upward; each enemy hit gave **50** points.
- Enemies break away and fly down at the player; enemies and the formation drop small green and
  yellow shots.
- Letter capsules fall from hit enemies: "B" and "P" were seen (power-ups *(inferred)*). Once
  the player was seen with a green shell instead of blue (frame 2 250), perhaps after a pick-up
  *(not determined)*.
- Getting hit costs one life (× 3 → × 2 → × 1 in the scripted run). Game over was not reached in
  3 000 frames.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move *(observed)* |
| A | fire *(observed)* |
| B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play only *(observed)*; no level banner was seen at the start. Level clear and game over were not
reached.

## Graphics

*(observed)* A daytime jungle (large leaves and grass in the foreground, blue sky with clouds);
cartoon insect sprites; pink and purple HUD lettering.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 160–180 sample starts per 500 frames through the run,
21–22 distinct waves.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

## Open questions

- What the B and P capsules do; points for diving enemies; how many levels.
