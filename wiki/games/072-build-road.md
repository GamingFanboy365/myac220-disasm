# Build Road (BUILD ROAD)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 72 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → PUZZLE, entry 11 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 72` |

A path-building puzzle in a jungle: blocks drop one at a time from the top of the screen, and the
player steers them sideways so that they pile into a way up for a little girl who walks to and
fro on her own; a gift box sits on top of a brick staircase *(observed: falling blocks, steering,
walking girl; inferred: the girl must reach the gift)*. Program 0x42 also runs
[Swim](024-swim.md), [Puzzle Connection](077-puzzle-connection.md),
[Transmover](079-transmover.md), [Balloon Boy](070-balloon-boy.md),
[Crazy Fighter](071-crazy-fighter.md), [Jumping Boy](075-jumping-boy.md),
[Rescue Pets](078-rescue-pets.md), [Motorboat](076-motorboat.md), Castle Smasher and Escape The
Trap.

Code entry points *(code, bank 4)*:

- `main` case 72 at 0x08E28E calls **`buildroad_main` (0x091B43)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08E297).
- The twin case 172 at 0x08E29C reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- HUD: three girl-face icons at top left (lives *(inferred)*), **SCORE 0000** and **TIME 080**
  counting down at top right.
- The girl (blonde, blue dress) starts at bottom left and walks right and back again by herself.
  At the right a staircase of brown bricks rises to a red gift box with a gold bow. Up at the
  left a ledge of two X-marked crates holds a small red-capped figure; a green plant-like
  creature and a red flower creature stand at the left edge.
- A slice of cake lay on the ground; when the girl walked over it SCORE became **0200**.
- Blocks (ice-blue, dark-blue with a disc, gold) fall slowly from the top one at a time. Holding
  Right moved a falling block to the right, and it landed on top of the staircase; the next block
  fell where it was steered.
- TIME fell from 080 (frame 200) to 060 (frame 1 199): about 50 frames per unit, a little faster
  than seconds. No game over or clear in 2 400 frames.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | steer the falling block *(observed)* |
| A, B, Up | effect not determined *(observed: no clear change)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. Level end, time-up and losing a life were not reached.

## Graphics

*(observed)* Lush cartoon jungle with giant trees and a waterfall, a cobbled green floor; glossy
block sprites; blue and red pixel HUD text.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 111–131 sample starts per 300 frames, 17
distinct waves; none while the pause box was up. Its three most-started waves are the same as
[Transmover](079-transmover.md)'s *(observed)*.

## Unused content

None found; not searched.

## Notes for ports

- 2-frame wait *(code)*. The TIME counter's rate (about 50 frames per unit) was measured in the
  emulator only.

## Open questions

- Whether the girl's walking can be controlled; what the creatures at the left do; what A/B do
  (drop faster? rotate?).
