# Track Racing

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 69 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → SPORT, entry 4 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 69` |

A top-down race on a winding circuit by the sea, four cars over three laps, with a car selection
screen first *(observed)*.

Program 0x12 is shared with 14 other games: [Robot War](056-robot-war.md), 30 Degree, [Cups Changing](058-cups-changing.md), Paopao, [West Cowboy](061-west-cowboy.md), Big Shot Checker, Happy Night, Bumper Balls, Sea Fight, [Highway Racing](068-highway-racing.md), Pocket Change, [Polar Slot Machine](081-polar-slot-machine.md), Brain Challenge, [Mini Soccer](083-mini-soccer.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 69 at 0x0C3BCF calls **`trackracing_main` (0x040000)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 169 at 0x0C3BDD runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- **CHOOSE A CAR**: one car at a time with its name, green and blue bars for **SPEED** and
  **CONTROL**, and arrows to change it. Right cycles through **BLAST WAVE** (red, number 21),
  **FLAMESTRIKE** (white), **BOREAS** (teal) and **FIREBALL** (red), then back to BLAST WAVE. A
  chooses.
- "LEVEL 01", a count **3, 2, 1**, "GO!". HUD: **RANK 1/4** at the bottom left and **LAP 1/3** at
  the bottom right.
- The track is dark asphalt with blue and white light dots along the middle, a starting area of
  pale hexagonal tiles, and water with boats, rocks, palm islands and a red-roofed building
  around it. Shield and star icons lie on the track as pick-ups *(inferred)*.
- With A held from GO the player's car drove off, but it ran into the outside of the first bend
  and stayed against the wall; the rank fell to 4/4.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to accelerate, and describes a three-lap race in which the
first places matter.

## Controls

| Button | Action |
|--------|--------|
| Left / Right (car select) | change car *(observed)* |
| A | choose car *(observed)*; accelerate in the race *(inferred: the car moved while A was held)* |
| D-pad (race) | steer *(from the Denver overview; Up and Left holds did not free the car from the wall)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

CHOOSE A CAR → LEVEL 01 → count → race *(observed)*. The end of a race was not reached.

## Graphics

*(observed)* A bright blue sea with patterned tiles, grey asphalt, small top-down car sprites; a
purple car-select screen with a chequered frame and flame-lettered title.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 132–196 sample starts per 300 frames throughout. Most
started waves: 0x1BC7CB, 0x1E0DB5, 0x1BBE71.

## Unused content

None found. All four cars were selectable; whether their SPEED and CONTROL bars differ was not
measured.

## Notes for ports

- Logic every second frame (wait argument 2).
- The handler is at 0x040000, the start of a 64K-word segment.

## Open questions

- How does steering work (relative to the car or absolute directions)?
- What do the shield and star pick-ups do?
