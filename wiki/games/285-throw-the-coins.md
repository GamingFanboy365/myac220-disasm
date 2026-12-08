# Throw the Coins (THROW THE COINS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 285 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → RELAX, entry 18 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 285` |

A wishing-well game: a boy in a turban throws coins at a pot in the middle of a palace fountain,
using an aiming cross and a power bar. Program 0x31 also runs [IQ Cow](271-iq-cow.md),
[Cafeteria](270-cafeteria.md), [Water Rescue](273-water-rescue.md), [Heroboy](276-heroboy.md)
and other Mini Games.

Code entry points *(code, bank 3)*: case 285 of the program's main switch, at 0x0B3CA7, calls
**`throwthecoins_main` (0x073728)**, then the frame wait with argument 2 (call at 0x0B3CB0).

## Gameplay

*(observed)*

- "LEVEL 1". HUD: **LEVEL 1**, **MISSION 30** (the target score) and **SCORE** across the top;
  at bottom right three throwables with counts: gold coins (2), silver coins (5) and a brown
  item, perhaps bread or a pastry (3). A small red arrow marks the type in use.
- The boy stands at the front; a red aiming cross moves over the fountain, and a vertical blue
  power bar beside him fills and empties.
- A throw that lands in the pot adds points shown on the spot: a gold coin **+10**, a silver coin
  **+6** (one shown as "+6"), the brown item **+3** (score steps 0 → 10 → 18 → 24 → 30 → 33 → 36;
  the per-type values are *inferred* from which count went down at each step). Misses add
  nothing.
- When all the throwables were used with SCORE 36 ≥ 30, "LEVEL 2" followed: **MISSION 40**, score
  back to 0, and a new stock of 3 gold, 4 silver, 2 brown *(observed)*.
- What happens when the stock runs out below the mission was not seen.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the aiming cross *(inferred: the cross was seen at different places after D-pad presses)* |
| A | throw (power taken from the bar) *(inferred)* |
| B | change the throwable type *(inferred from the red arrow moving)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL n → throws → next level *(observed)*. The failure case was not reached.

## Graphics

*(observed)* A sunny palace courtyard with domes and towers, a round stone fountain with arcing
water jets and an urn in the centre, a large cartoon boy and coin icons.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 105–120 sample starts per 500 frames through the run.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 3)* `throwthecoins_main` (0x073728) is the per-frame handler; `throwthecoins_init`
(0x0737B2) runs on entry. Game routines have not been named.

## Open questions

- The exact role of the power bar, whether hitting the urn's rim scores less, and the fail case.
