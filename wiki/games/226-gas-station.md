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

LEVEL 1 → play *(observed)*. Time-up, level-clear and level 2 were not reached in play. In code
the level is cleared when the money reaches the target; a screen with a menu follows (contents
not identified) and then the next level. When the time runs out a time-up banner and GAME OVER
lead back to the menu. After **level 8** a final banner ends the game *(code, bank 4,
`gasstation_state_level_clear` 0x038F24)*.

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

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `gasstation_main` / `gasstation_init` | 0x038D0C / 0x038D64 | per-frame handler / set-up on entry (music 0x0B) |
| `gasstation_load_level` | 0x038DDF | state 0: time, money target, cars by level |
| `gasstation_level_intro` | 0x039387 | state 1: LEVEL banner |
| `gasstation_state_play` / `gasstation_update_timer` | 0x038EFF / 0x0396E2 | state 2: pointer, cars, HUD; time − 1 per 30 game frames |
| `gasstation_state_level_clear` | 0x038F24 | state 3: money reached the target; next level or all done |
| `gasstation_state_next_level_screen` | 0x03C2B5 | state 7: a screen with a menu between levels |
| `gasstation_state_time_up` / `gasstation_state_game_over` | 0x03945E / 0x039317 | states 6 and 5 → menu |
| `gasstation_state_game_complete` | 0x03926D | state 4: after level 8 → menu |
| [0x1601] / [0x1600] / [0x1602] | RAM | state / frames in the state / level |
| [0x1603] / [0x1609] | RAM | money / target |
| [0x1606] / [0x16D6] | RAM | time (m:ss) / cars |
| `gasstation_move_pointer` / `gasstation_draw_pointer` | 0x039048 / 0x03B6EE | the glove pointer (faster after 30 frames held); reads A |
| `gasstation_car_timer` / `gasstation_car_arrives` | 0x03C21C / 0x03ADEF | a car every interval (table 0xA032 by level) into a free waiting place, sfx 0x31 |
| `gasstation_random_car` | 0x03AEC0 | car body 0x25, 0x28 or 0x2B by rand(3) |
| `gasstation_draw_cars` | 0x039E5D | runs and draws each car's state (+5, 0–5) |
| `gasstation_draw_money` / `gasstation_draw_level` | 0x03956A / 0x0396A9 | HUD |
| 0x1614 / 0x1654, 0x1664, 0x1674 | RAM | car records (0x10 words) / the three waiting places at the right |

## Open questions

- How a car is moved to the pump and served, what the store and bin are for, and how much each
  service pays.
- What happens when a car's heart runs out? *(code, known so far)* Cars arrive at the level's
  interval (table 0xA032) into three waiting places at the right, each with one of three bodies;
  a car waits only if a place is free (`gasstation_car_arrives` 0x03ADEF).
