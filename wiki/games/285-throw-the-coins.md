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
- What happens when the stock runs out below the mission was not seen in play. *(code)* At the end
  of a level `throwthecoins_level_result` (0x0764A6) shows banner frame 0 with sfx 0x1B when SCORE
  [0x162C] ≥ MISSION [0x1603] (cleared), otherwise frame 5, the failure banner, with sfx 0x05
  (frame 4 is shown instead when [0x1602] is set; what that flag means was not followed).
- Controls checked in a later run: B at frame 400 left the red type arrow on the gold coin; Left
  held at frames 500–540 moved it to the brown item (wrapping round), Up did nothing, and Right
  moved it back to the gold coin *(observed)*. In play the code reads only Left, Right (also held)
  and A (`throwthecoins_handle_input` 0x073FA9).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | choose the throwable type (the red arrow; wraps round) *(observed)*. An earlier version of this article had the D-pad move the aiming cross; the cross is not steered by the D-pad, as only Left/Right and A are read in play *(code)* |
| A | throw (power taken from the bar) *(inferred)* |
| B | not read in play *(code)*; no effect *(observed)*. An earlier version of this article had B change the type |
| Up / Down | not read in play *(code)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL n → throws → next level *(observed)*. The failure case was not reached; in code it shows the
failure banner (frame 5 of sprite 0xA5) at the end of the level.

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
(0x0737B2) runs on entry.

| Routine or RAM | Address | Role |
|---|---|---|
| `throwthecoins_setup_screen` | 0x0738C8 | state 0: palettes, TEXT map, then the music |
| `throwthecoins_level_banner` | 0x0767E3 | LEVEL n before play |
| `throwthecoins_update_play` | 0x07398B | per-frame play: aim, flight, landing, pop-ups, HUD |
| `throwthecoins_handle_input` | 0x073FA9 | Left/Right and A, the only keys read in play |
| `throwthecoins_fly_throwable` | 0x0742B1 | the thrown coin's flight (3D, sine/cosine) |
| `throwthecoins_draw_hud` / `throwthecoins_draw_stock` | 0x073AC4 / 0x0741D9 | LEVEL, MISSION, SCORE / the three types and counts |
| `throwthecoins_level_result` | 0x0764A6 | cleared or failure banner |
| [0x1603] / [0x162C] | RAM | MISSION / SCORE |

## Open questions

- The exact role of the power bar and how the aiming cross moves; whether hitting the urn's rim
  scores less; what follows the failure banner. (Answered: B is not used; Left/Right choose the
  type.)
