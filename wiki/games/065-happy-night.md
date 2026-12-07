# Happy Night (HAPPY NIGHT)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 65 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → TABLE, entry 9 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 65` |

A one-button flying game at night: a yellow chick flaps over a city street and lands on the roofs of
passing buses and vans *(observed)*.

Program 0x12 is shared with 14 other games: [Robot War](056-robot-war.md), [30 Degree](057-30-degree.md), [Cups Changing](058-cups-changing.md), [Paopao](059-paopao.md), [West Cowboy](061-west-cowboy.md), [Big Shot Checker](064-big-shot-checker.md), [Bumper Balls](066-bumper-balls.md), [Sea Fight](067-sea-fight.md), [Highway Racing](068-highway-racing.md), [Track Racing](069-track-racing.md), [Pocket Change](080-pocket-change.md), [Polar Slot Machine](081-polar-slot-machine.md), [Brain Challenge](082-brain-challenge.md), [Mini Soccer](083-mini-soccer.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 65 at 0x0C3B74 calls **`happynight_main` (0x082608)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 1: game logic runs every frame (60 times a second).
- The twin case 165 at 0x0C3B85 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **SCORE** (top left) and a vertical yellow bar at the right edge (energy *(inferred)*).
- Buses, an ambulance, cars and vans drive along the road. When the chick lands on a roof, a sign on the
  roof shows a number and the screen says "NICE LANDING!" or "SMOOTH LANDING!"; one landing gave +100.
- The score also rose by 10 at a time while the chick was in the air.
- A hot-air balloon and a blue flask were seen in the sky (items *(inferred)*).
- A results screen followed (frame 900 in the scripted run): **RESULTS**, **HI-SCORE 20000**, **TOTAL
  CARS 6**, **TOTAL SCORE 160**, "TRY AGAIN!"; then a new game started at SCORE 0.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives A to fly or drop and the aim as flying the hero as far as possible.

## Controls

| Button | Action |
|--------|--------|
| A | flap/fly up *(observed: a press lifted the chick)* |
| Other buttons | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

Play → RESULTS (with a fixed HI-SCORE 20000 *(observed in two runs)*) → play again *(observed)*.

## Graphics

*(observed)* Night skyline with lit windows, a crescent moon, clouds and palm trees; large detailed bus sprites in several colours.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 65 -f 2400`, no input)* Sample starts per 300 frames: 69, 71, 75, 70, 78, 61, 76, 70;
22 distinct waves; most started: 0x1E0DB5, 0x1D4A3D, 0x1E0A4F. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found; not searched.

## Notes for ports

- Logic every frame (wait argument 1) *(code)*.
- The case sets 0x1FED and 0x1FEE before the wait *(code)*.

## Open questions

- What ends a flight (energy bar empty, falling to the road?).
- Is HI-SCORE ever replaced by the player's score?
