# 30 Degree (30 DEGREE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 57 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → RELAX, entry 9 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 57` |

A downhill race against the clock: a pink character balancing on a big striped ball rolls down a
sloping road, jumping obstacles and using a speed boost. The symbol name is `degree30_main`.
Program 0x12 also runs [Cups Changing](058-cups-changing.md),
[Polar Slot Machine](081-polar-slot-machine.md), [PaoPao](059-paopao.md), the hidden
[Diamond Forest](060-diamond-forest.md) and other Mini Games.

Code entry points *(code, bank 1)*: case 57 of the program's main switch, at 0x0C3AF0, calls
**`degree30_main` (0x03FFD7)**, then the frame wait with argument 1 (call at 0x0C3AF9).

## Gameplay

*(observed)*

- HUD: a clock at top left starting at **1:00** and a distance left at top right starting near
  **1998 m**; a wedge-shaped boost gauge at bottom right.
- The road slopes up to the right across the screen (the view is tilted, which probably gives the
  name *(inferred)*); palm trees, mountains and clouds scroll past.
- Obstacles on the road: pink traffic cones and brown bottles. Bananas float in the air, and a
  bird flies over now and then.
- The character jumps with the ball (seen high in the air), and sometimes falls off and sits on
  the road beside the ball before getting back on (frames 1 375 and 2 000), losing time
  *(inferred)*.
- When the gauge is filled, a flame trail appears behind the ball and the distance falls about
  four times as fast (about 120 m per 125 frames instead of about 31) *(observed)*. The gauge
  filled after bananas were collected *(inferred)*.
- The clock ran at real time (0:15 left at frame 2 875 with about 1 025 m to go). The finish and
  the time-out were not reached.

## Controls

| Button | Action |
|--------|--------|
| A | jump *(inferred: the jumps came after A presses)* |
| B | boost when the gauge is full *(inferred)* |
| Left / Right, Up / Down | effect not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Only the race screen was seen. What happens when the clock reaches 0:00 with distance left was
not seen.

## Graphics

*(observed)* A bright tilted road with white lane marks, palm trees, a snow-capped mountain and
clouds; a pink spiky-haired character on a red-and-cream striped ball; pink/purple outlined
digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 300–325 sample starts per 500 frames during the race.
With the emulator build that fixes the song-loop timing, a 2 700-frame run with no input started
176–205 samples per 300 frames from start to end, with no gap *(observed)*. Earlier builds stopped
all sound partway through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 1 *(code)*.

### Code map

*(code, bank 1)* `degree30_main` (0x03FFD7) is the per-frame handler; `degree30_init` (0x03FF6F)
runs on entry and `degree30_start` (0x04FBE9) is mode 0 ([0x1600] = 0 → 5). No game routines
have been named yet.

## Open questions

- Exact key mapping (jump / boost), what a cone or bottle costs, and whether there are later
  courses.
