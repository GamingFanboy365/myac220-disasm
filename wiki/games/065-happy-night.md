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

Program 0x12 is shared with 14 other games: [Robot War](056-robot-war.md), [30 Degree](057-30-degree.md), [Cups Changing](058-cups-changing.md), [PaoPao](059-paopao.md), [West Cowboy](061-west-cowboy.md), [Big Shot Checker](064-big-shot-checker.md), [Bumper Balls](066-bumper-balls.md), [Sea Fight](067-sea-fight.md), [Highway Racing](068-highway-racing.md), [Track Racing](069-track-racing.md), [Pocket Change](080-pocket-change.md), [Polar Slot Machine](081-polar-slot-machine.md), [Brain Challenge](082-brain-challenge.md), [Mini Soccer](083-mini-soccer.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 65 at 0x0C3B74 calls **`happynight_main` (0x082608)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 1: game logic runs every frame (60 times a second).
- The twin case 165 at 0x0C3B85 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **SCORE** (top left) and a vertical yellow bar at the right edge: the energy, 0–70
  (`happynight_draw_energy` 0x0AF97C) *(code)*.
- Buses, an ambulance, cars and vans drive along the road. When the chick lands on a roof, a sign on the
  roof shows a number and the screen says "NICE LANDING!" or "SMOOTH LANDING!"; one landing gave +100.
- The score also rose by 10 at a time while the chick was in the air.
- A hot-air balloon and a blue flask were seen in the sky (items *(inferred)*).
- *(code, bank 1, ninth pass)* **Energy.** Each flap (A) costs 8 energy; at 0 the chick drops
  instead (`happynight_flap` 0x0823CD). Landing on a new car scores **+200** if the last button was
  A (a flap) or **+100** after B (a drop), and refills the energy (`happynight_chick_update`
  0x080872). In the air each car passed over gives **+10** (`happynight_count_cars_passed`
  0x0817C8), with a message every 20 cars in one jump.
- *(code, ninth pass)* **Items** come every 700 frames (`happynight_item_timer` 0x08212B): a bad
  one costs 30 energy (sfx 0x23), a good one fills the energy (`happynight_take_item` 0x08191D).
- *(code, ninth pass)* **End.** The flight ends when the chick hits a car's side (crash) or reaches
  the street; then the results follow.
- A results screen followed (frame 900 in the scripted run): **RESULTS**, **HI-SCORE 20000**, **TOTAL
  CARS 6**, **TOTAL SCORE 160**, "TRY AGAIN!"; then a new game started at SCORE 0.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives A to fly or drop and the aim as flying the hero as far as possible.

## Controls

| Button | Action |
|--------|--------|
| A | flap/fly up *(observed: a press lifted the chick)* |
| B | drop off the roof *(code, `happynight_drop` 0x0823A7; observed: B at frame 500 reached it at frame 501, and it was not reached without input)* |
| Left / Right | walk along the roof the chick stands on (the cars shift under it), up to the roof's ends *(code, `happynight_walk_on_roof` 0x08245B; observed: with Right held 500–530 car 0's x [0x18AD] ended at 0xD4 instead of 0xE0)* |
| Up / Down | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

Play → RESULTS (with a fixed HI-SCORE 20000 *(observed in two runs)*) → play again *(observed)*.

## Graphics

*(observed)* Night skyline with lit windows, a crescent moon, clouds and palm trees; large detailed bus sprites in several colours.

*(code, bank 1, tenth pass; each layer observed missing with its routine patched to return at
once, catalog 65)* The scenery is three sprite layers:

- **Sky:** the moon and clouds (4 records at 0x19CD) move only every other frame and are drawn
  at half the vertical view shift, a parallax layer (`happynight_sky_update` 0x080341).
- **Roadside:** the palm trees (4 records at 0x17FD) wrap from x −100 to 0x1A4 and take the next
  frame from a fixed sequence (table 0xB693) each time (`happynight_roadside_update` 0x082272).
- **Road:** the grey road and the yellow and white kerb line (6 records at 0x174F) along the
  bottom of the screen (`happynight_road_update` 0x081F7F).

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 65 -f 2400`, no input)* Sample starts per 300 frames: 69, 71, 75, 70, 78, 61, 76, 70;
22 distinct waves; most started: 0x1E0DB5, 0x1D4A3D, 0x1E0A4F. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

- The scan re-found the banner states 2, 4 and 6 of `happynight_banner_update` (0x0AFF60).
- Nothing confirmed. The dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) lists 8 unreached routines at 0x080183–0x081A62 in bank 1 (855 words) that use the state and level variables 0x1600/0x1601/0x160D and draw sprites *(code)*. None of it was run, so whether it draws anything is not known; see [Games: unused content](../unused-content-games.md).

## Notes for ports

- Logic every frame (wait argument 1) *(code)*.
- The case sets 0x1FED and 0x1FEE before the wait *(code)*.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `happynight_main` / `happynight_init` | 0x082608 / 0x0802DD | per-frame handler / set-up on entry |
| `happynight_play_reset` / `happynight_play_show` | 0x081D14 / 0x082334 | state 0: about 30 play variables, scene |
| `happynight_read_input` | 0x08250B | state 1: A (sfx 0x31), B, Left/Right |
| `happynight_game_end` | 0x0801BF | flight over → results banner state 0x0E |
| `happynight_results_show` / `happynight_results_wait` | 0x0AFACC / 0x0AFC0D | RESULTS panel; A plays again |
| `happynight_banner_update` | 0x0AFF4D | banner states (table 0xB6C4); only 0, 1, 0x0E, 0x0F used |
| [0x1600] / [0x1601] | RAM | main state (0 set-up, 1 play, 2 banner) / banner state |
| [0x1610]:[0x1611] | RAM | score |
| [0x1612]:[0x1613] | RAM | hi-score (20000 preset) |
| [0x1617]:[0x1618] | RAM | TOTAL CARS |
| `happynight_flap` / `happynight_drop` / `happynight_walk_on_roof` | 0x0823CD / 0x0823A7 / 0x08245B | A, B, Left/Right |
| `happynight_chick_update` / `happynight_count_cars_passed` | 0x080872 / 0x0817C8 | landing points, crash, street / +10 a car |
| `happynight_item_timer` / `happynight_take_item` | 0x08212B / 0x08191D | item every 700 frames / energy −30 or full |
| `happynight_sky_update` / `happynight_roadside_update` / `happynight_road_update` | 0x080341 / 0x082272 / 0x081F7F | scenery layers: moon and clouds (parallax) / palm trees (sequence 0xB693) / road and kerb |
| [0x160F] / [0x1628] | RAM | energy 0–70 / car the chick stands on (−1 in the air) |

## Open questions

- (Answered: a flight ends on a crash into a car's side or on reaching the street; empty energy
  makes the chick drop *(code)*.)
- Is the hi-score kept between sessions? The results screen replaces it with the score when the
  score is higher (`happynight_results_show` 0x0AFACC) *(code)*, but it lives in the game's RAM
  block 0x1600–, which is cleared on entry, so it is probably lost on leaving *(inferred)*. The
  stage-clear, game-over and all-clear banners of the template are never set: the game has no
  levels and no game over, only RESULTS and a new flight *(code, bank 1)*.
