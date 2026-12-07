# Sea Fight (SEA FIGHT)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 67 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → PUZZLE, entry 10 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 67` |

A sea battle on a grid: the player's white-sailed ship sits in the middle while purple-sailed
pirate ships close in step by step; when two pirates run into each other they become a wreck and
the player scores *(observed)*. The chase-and-collide idea resembles the old computer game
Chase / BSD *robots*, where pursuing robots are destroyed by colliding with each other (checked
with a web search: [Wikipedia, "Chase (video game)"](https://en.wikipedia.org/wiki/Chase_(video_game)));
no link between the two was checked. Program 0x12 also runs
[Big Shot Checker](064-big-shot-checker.md), [Pocket Change](080-pocket-change.md),
[Brain Challenge](082-brain-challenge.md), [Robot War](056-robot-war.md),
[West Cowboy](061-west-cowboy.md), [Cups Changing](058-cups-changing.md),
[Polar Slot Machine](081-polar-slot-machine.md), [Mini Soccer](083-mini-soccer.md) and other
Mini Games.

Code entry points *(code, bank 1)*:

- `main` case 67 at 0x0C3BA3 calls **`seafight_main` (0x07FBF6)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` (0x0CB886) with argument 1 (call at 0x0C3BAC).
- The twin case 167 at 0x0C3BB1 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- "START", then a sea grid of about 10 × 10 squares with a whirlpool in each corner and three
  small green islands. HUD on a parchment scroll at the left: **SCORE 00000**, three ship's-wheel
  icons (two lit, one dark at the start), a drawing of a galleon, and **LEVEL 1** on a round dial.
- Pirate ships (purple sails) start near the edges; the player's ship starts in the middle.
- The pirates move only after the player acts: nothing moved while the D-pad alone was pressed;
  after A or B the pirates sailed one step closer (wakes visible). The game is probably
  turn-based *(inferred)*.
- A showed a target ring next to the player's ship. B fired cannonballs from both sides of the
  ship (black balls, then white splashes).
- In the generic run two pirates crashed into each other next to the player: a wreck with a skull
  stayed on the square, **SCORE 00300** appeared, and one more wheel icon went dark (a life lost?
  *(inferred)*). A different ship with a green flag then appeared at the bottom edge.

## Controls

| Button | Action |
|--------|--------|
| D-pad | no visible movement of the ship; perhaps moves the target ring *(inferred)* |
| A | shows a target ring next to the ship; pirates move *(observed)* |
| B | fires cannonballs from the ship's sides; pirates move *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

START → play *(observed)*. Level end and game over were not reached.

## Graphics

*(observed)* A deep-blue sea with a fine grid, animated whirlpools in the corners, small sprite
ships seen from above at an angle; an old-map parchment HUD with brown woodcut lettering.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 113–132 sample starts per 300 frames, 17
distinct waves; none while the pause box was up.

## Unused content

None found; not searched.

## Notes for ports

- 1-frame wait *(code)*.

## Open questions

- How the player's ship moves (A then a direction?); what the wheel icons count; the role of the
  whirlpools and of the green-flag ship.
