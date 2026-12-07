# Gas Station (GAS STATION)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 226 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → VENTURE, entry 11 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 226` |

A time-management game at a filling station: cars drive in and wait, each with a heart showing its
patience, and the player has a money target to reach before the clock runs out. Program 0x41 also
runs [Good Fisherman](218-good-fisherman.md), [Open Gold Box](221-open-gold-box.md),
[Cake Store](232-cake-store.md), [Cake Party](215-cake-party.md),
[Super Porter](225-super-porter.md), the hidden [Gold Miner](217-gold-miner.md) and other Mini
Games.

Code entry points *(code, bank 4)*: case 226 of the program's main switch, at 0x08E439, calls
**`gasstation_main` (0x038D0C)**, then the frame wait with argument 2 (call at 0x08E442).

## Gameplay

*(observed)*

- "LEVEL 1" in large red letters. HUD along the bottom: **time 05:00**, a banknote icon with
  **00000 / 01500** (money earned / target) and **LEVEL 01**.
- The forecourt: a shop with a red awning and a "STORE" sign at the top, where a woman in a red
  apron stands at the till; a petrol pump on an island in the middle; two empty parking islands;
  a "STOP" circle painted on the ground; a rubbish bin at top left and a vending machine at top
  right.
- A red car with a blonde driver drives in at the right and waits with a red heart over it; a
  green car joins later. Hearts darken as the cars wait *(observed: one heart went dark red after
  about 1 000 frames)*.
- A white glove pointer moves with the D-pad. Over a car the car gets a red outline. A pressed on
  the car did not send it to the pump in the runs, and no money was earned in 3 000 frames.
- The clock ran at about real time (05:00 → 04:16 between frames 250 and 2 875).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove pointer *(observed)* |
| A | select (a car is outlined in red under the pointer) *(observed outline; the follow-up action was not found)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 1 → play *(observed)*. Time-up, level-clear and level 2 were not reached.

## Graphics

*(observed)* A bright top-down forecourt in grey and purple with white parking islands, cartoon
cars with visible drivers, a heart icon per car, and an italic red/yellow HUD.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Many sample starts (about 210–325 per 500 frames) through the
whole run with and without input; no sound stop seen. The two runs started exactly the same number
of samples, so the sound did not react to the inputs used.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

## Open questions

- How a car is moved to the pump and served, what the store and bin are for, and how much each
  service pays.
- What happens when a car's heart runs out?
