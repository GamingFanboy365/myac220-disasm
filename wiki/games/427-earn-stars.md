# Earn Stars (EARN STARS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 427 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → PUZZLE, entry 29 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 427` |

A space aiming puzzle: the player points an arrow, and A sends a fiery red creature flying in from
the edge of the screen; its path bends around ringed planets, and green star creatures float
nearby to be collected *(observed: launching and bent paths; inferred: stars are the targets,
planets attract)*. Program 0x51 also runs [Button Jumper](424-button-jumper.md),
[Cylinders](429-cylinders.md), [Dudu Rush](426-dudu-rush.md),
[Earth Shaker](428-earth-shaker.md), [Balance Ball](421-balance-ball.md),
[Balloon Archer](422-balloon-archer.md), [Air Defense](420-air-defense.md),
[Bubble Shooter](423-bubble-shooter.md) and [Colorful Box](425-colorful-box.md).

Code entry points *(code, bank 5)*:

- `main` case 427 at 0x08FC0B calls **`earnstars_main` (0x095B54)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08FC14).
- The twin case 527 at 0x08FC19 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.
- `earnstars_main` calls `sound_play_music` (0x08CBF2) at 0x095BF5 *(code)*.

## Gameplay

*(observed)*

- "Level 1" banner over a blue nebula with a moon and small asteroids. HUD: **Level 1** at top
  left, a small number (**0**) at top right (stars earned? *(inferred)*).
- Level 1: two white-and-purple ringed planets, two small green star-shaped creatures, and a
  yellow arrow cursor in the middle.
- The D-pad moves the arrow freely (it slides while held). A launched a red creature with a flame
  trail from a screen edge some frames later; the creatures flew across the screen, and their
  paths curved near the ringed planets. In the runs none touched a green star and the counter
  stayed 0.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the arrow *(observed)* |
| A | launch a red creature *(observed; how the arrow sets its path was not worked out)* |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Level n → play *(observed)*. Collecting a star, level end and later levels were not reached.

## Graphics

*(observed)* A photo-like deep-space background; glossy ringed planets; small animated star and
comet creatures with bright flame trails; a yellow italic HUD font.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 108–136 sample starts per 300 frames, 28
distinct waves (the most of the PUZZLE games); none while the pause box was up.

## Unused content

None found; not searched.

## Notes for ports

- 2-frame wait *(code)*.

## Open questions

- Where the creature starts and how the arrow aims it; whether the planets pull or deflect; how
  many shots a level allows.
