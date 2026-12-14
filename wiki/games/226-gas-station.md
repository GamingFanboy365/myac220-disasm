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
- A white glove pointer moves with the D-pad. Over a car the car gets a red outline. A tap on
  the car does not send it to the pump; the car has to be **dragged** with A held (see below).
  No money was earned in the earlier 3 000-frame runs, which only tapped A.
- *(observed)* With `-c 226`, the pointer moved onto the waiting red car (Right held frames
  600–640, Down 650–665), A held from frame 680 to 800 while the pointer moved left and up: the
  car followed the glove, and on release over the island next to the pump it parked there (bay
  record 0, in-use word 0x1621 set at frame 802). A first try released lower, off the island, and
  the car went back to its waiting place.
- The clock ran at about real time (05:00 → 04:16 between frames 250 and 2 875).

### Rules *(code, bank 4, seventh pass)*

- **Hotspots.** The screen has 17 hotspots: the till (0), four shelves (1–4), the bin (5), the
  four bay machines (6–9), the four bays (10–13) and three waiting places at the right (14–16)
  (rectangles at 0xA080). An A press on hotspots 0–13 adds it to a queue of up to 50 jobs, and
  the attendant walks to the queued hotspots in turn (`gasstation_handle_pointer` 0x03B83E,
  `gasstation_update_attendant` 0x03BB8E).
- **Moving cars.** A held on a waiting car starts a drag; on release over a free bay the car moves
  into that bay, anywhere else it goes back (`gasstation_drop_car` 0x03BAC3).
- **Jobs** (`gasstation_do_task` 0x03BE9E): at a bay machine the attendant starts serving the car
  in that bay (sfx 0x34); the service runs faster in better bays (kind 1–3, rates 1, 2, 3). Part
  way through, a car may ask for a shop item, which then appears on a shelf; the attendant picks
  it up at the shelf and takes it to the car. At a bay with a served car he takes the fare
  (sfx 0x33) and the car leaves. The bin throws away what he carries. At the till he banks the
  fares he holds (sfx 0x32): **fares only count once banked**, and the level is cleared when the
  money then reaches the target.
- **Fares** (`gasstation_add_fare` 0x03C17B): 35, 30, 20 or 15 by how impatient the car was
  (impatience 1–3, 4–7, 8–11, 12–15), plus 10 if the car got the item it asked for.
- **Patience.** A waiting car's impatience grows by one every 100 frames (the heart darkens);
  past 15 it leaves and the money drops by 10, not below 0 (`gasstation_car_waiting` 0x03A0E0).
  A served car left waiting to pay leaves at the end of its patience with a penalty of 20 or 30
  (`gasstation_car_waiting_to_pay` 0x03A8BB); a car waiting for its item also leaves with a
  penalty.
- **Money on screen** is ten times the stored value *(observed)*: the level 1 target [0x1609] is
  150 and the HUD shows 01500, so a fare of 35 shows as 350.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove pointer *(observed)* |
| A (press) | queue a job at the hotspot under the pointer for the attendant *(code, 0x03B83E)* |
| A (hold and drag) | move a waiting car to a bay *(observed)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 1 → play *(observed)*. Time-up, level-clear and level 2 were not reached in play. In code
the level is cleared when the money reaches the target; a **shop** follows and then the next
level. *(observed)* Forced with `MYAC_POKE="1603=1500@650;1600=0@700;1601=3@700"` (the money
poke is hex), the level-clear state went on to state 7 at frame 876 and showed a **SHOP** panel
with four choices: **Speed Up** $2000, **B CLASS Service Station** $1700, **A CLASS Service
Station** $5000 (the level 1 prices) and **Continue Game**, with "Your money" and "Buy In" lines.
*(code)* Left/Right move the cursor, A puts a choice in the basket if the money left covers it,
B takes it back out; Continue Game pays, upgrades the bays (B class = bay kind 2, A class = kind
3, matched by their order on screen *(inferred)*) and the attendant's speed [0x1610] (5 at the start), and starts the next level
(`gasstation_shop_input` 0x03C776). Prices come from the tables 0xA04A–0xA06A by level. When the time runs out a time-up banner and GAME OVER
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
| `gasstation_state_next_level_screen` | 0x03C2B5 | state 7: the shop between levels |
| `gasstation_handle_pointer` / `gasstation_hotspot_at_pointer` | 0x03B83E / 0x03B719 | highlight, queue jobs, start a drag |
| `gasstation_drag_car` / `gasstation_drop_car` | 0x03BA6E / 0x03BAC3 | drag a waiting car; drop it in a free bay |
| `gasstation_update_attendant` / `gasstation_do_task` | 0x03BB8E / 0x03BE9E | attendant walks the job queue / does the job |
| `gasstation_add_fare` | 0x03C17B | 35/30/20/15 by impatience, +10 with the item |
| `gasstation_car_drive_in` … `gasstation_car_drive_out` | 0x039FB5–0x03ABD4 | car states 0–5 |
| `gasstation_put_item_on_shelf` | 0x03986C | the item a car asks for appears on a shelf |
| `gasstation_bay_rate` | 0x03BB7A | bay kind 1–3 → service rate 1–3 |
| `gasstation_shop_input` | 0x03C776 | shop: speed, B class bay, A class bay, continue |
| 0x160A / [0x1610] | RAM | attendant record / his speed |
| [0x1714] | RAM | fares carried, not yet banked |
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

- (Answered: cars are dragged to a bay with A held *(observed)*; A presses queue jobs for the
  attendant; the shelves hold items cars ask for, the bin throws away what he carries; fares are
  15–35 plus 10, banked at the till; a car whose heart runs out leaves with a penalty *(code)*.)
- A full level played by hand, to check the fares and penalties on screen. Cars arrive at the
  level's interval (table 0xA032) into three waiting places at the right, each with one of three
  bodies; a car waits only if a place is free (`gasstation_car_arrives` 0x03ADEF) *(code)*.
