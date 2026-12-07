# Puzzle Ball (PUZZLE BALL)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 287 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → PUZZLE, entry 27 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 287` |

A build-a-track puzzle in an isometric room: a red ball waits in a hole in the right-hand wall, a
hole is cut in the floor, and a parts panel offers floor pieces (ramps, blocks) with counts. The
aim is presumably to place the given parts so that the ball, once started, rolls into the floor
hole *(inferred from the layout and the START button; no part was placed in the runs)*. Program
0x31 also runs [Silversphere](272-silversphere.md),
[Bomb Chain Unlimited](277-bomb-chain-unlimited.md), [Seven](280-seven.md),
[Move Squares](281-move-squares.md), [Hell Marksman](269-hell-marksman.md),
[Anti Gravity Robo](274-anti-gravity-robo.md), [IQ Cow](271-iq-cow.md),
[Water Rescue](273-water-rescue.md) and other Mini Games.

Code entry points *(code, bank 3)*:

- `main` case 287 at 0x0B3CD3 calls **`puzzleball_main` (0x0AE3FC)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x0B3CDC).
- The twin case 387 at 0x0B3CE1 reads the return catalog from [0x2161] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- The room: two tiled grey walls and a 7 × 7 tiled floor on a grey background; the red ball sits
  in a square hole in the right wall; a dark round hole in the floor.
- Top left: an **ERASE** label with an eraser-like icon. Top right of the room: a clock starting at
  **01:00** and counting down at about real time (00:45 about 920 frames later).
- Parts panel (2 columns × 3 rows): six floor pieces (a flat tile, a ramp, a tile with a hole or
  funnel, a raised tile, a cube and a slope), each with a count; on level 1 only the ramp shows
  **2**, the others 0. Below: **LEVEL 1**, **START**, **RESET**.
- A white glove sits on the parts panel. A on the first part gave no visible effect; the glove
  did not move clearly to other parts with the D-pad in the scripts tried.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove *(observed: small moves within the panel)* |
| A, B | no visible effect in the runs *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. Placing parts, START, time-up and level 2 were not reached.

## Graphics

*(observed)* Clean grey 3D-rendered room and parts icons on teal buttons; white pill-shaped
buttons; a small gold stopwatch icon.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* only 18–25 sample starts per 300 frames, 11
distinct waves: a sparse, quiet tune, with no gap through the run; none while the pause box was
up.

## Unused content

None found; not searched.

## Notes for ports

- 2-frame wait *(code)*; clock at about real time *(observed)*.

## Open questions

- How a part is chosen and placed (and what ERASE and RESET do); what happens when time runs
  out.
