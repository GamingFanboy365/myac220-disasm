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
- A throw that lands in the pot adds points shown on the spot (score steps 0 → 10 → 18 → 24 → 30
  → 33 → 36 in one run). An earlier version of this article read these as fixed values per type
  (gold +10, silver +6, brown +3). The points depend on the zone of the pot as well as the type:
  inner zone gold / silver / brown **8 / 6 / 3**, outer zone **10 / 8 / 5**
  (`throwthecoins_score_throw` 0x076112) *(code, tenth pass)*. *(observed)* In a `-c 285` run with
  A every 45 frames the SCORE word [0x162A] went 0 → 8 → 16 → 19 → 22 → 25 → 31 → 37 → 43 → 49 →
  55: two golds at 8, three browns at 3 and five silvers at 6, all inner-zone values, where the
  first run's gold had scored 10. Misses add nothing.
- After each throw the boy moves on to one of 14 spots (table 0xB2E3), and each level gives
  10 throws and a stock from table 0xB2B3 (`throwthecoins_next_spot` 0x073C46) *(code)*.
- When all the throwables were used with SCORE 36 ≥ 30, "LEVEL 2" followed: **MISSION 40**, score
  back to 0, and a new stock of 3 gold, 4 silver, 2 brown *(observed)*.
- What happens when the stock runs out below the mission was not seen in play. *(code, corrected
  in the tenth pass)* [0x1602] is set to 1 when SCORE [0x162A] reaches MISSION [0x162B]. At the
  end of a level `throwthecoins_level_result` (0x0764A6) shows banner frame 4 of sprite 0xA5 with
  sfx 0x1B when [0x1602] is clear (mission missed; then back to the menu), frame 0 when the last
  level [0x1603] is done (then the menu), and otherwise frame 5 and the next level. An earlier
  version had frames 0 and 5 the other way round and read [0x162C] / [0x1603] as SCORE /
  MISSION. *(observed)* At the end of level 1 with SCORE 55 ≥ 30 the banner read
  **COMPLETED!** (frames 2 040–2 100), so frame 5 is the clear banner; [0x1602] was written 1 at
  frame 2 015 and LEVEL [0x162C] went 1 → 2 at frame 2 145.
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

LEVEL n → throws → COMPLETED! → next level *(observed)*. The failure case was not reached; in code
it shows the failure banner (frame 4 of sprite 0xA5, sfx 0x1B) and returns to the menu, and after
the last level frame 0 and the menu *(code)*. [0x1603] held 9 in the run, which suggests nine
levels *(inferred)*.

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
| `throwthecoins_level_result` | 0x0764A6 | banner: frame 4 missed, 0 last level done, 5 cleared |
| `throwthecoins_score_throw` | 0x076112 | points by zone and type: inner 8/6/3, outer 10/8/5 |
| `throwthecoins_next_spot` | 0x073C46 | the boy's next of 14 spots; stock and 10 throws per level |
| [0x162C] / [0x162A] / [0x162B] | RAM | LEVEL / SCORE / MISSION *(observed: 1 → 2, 0 → 55, 30)*; corrected from "[0x1603] / [0x162C] MISSION / SCORE" |
| [0x1603] / [0x1602] | RAM | the last level (9 in the run) / mission reached |
| [0x1643]–[0x1645] / [0x1646] | RAM | stock of the three types / throws left |

## Open questions

- The exact role of the power bar and how the aiming cross moves. (Answered: B is not used;
  Left/Right choose the type; the pot has an inner and an outer zone with different points, and
  the failure banner returns to the menu *(code)*.)
