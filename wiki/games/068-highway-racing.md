# Highway Racing

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 68 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → SPORT, entry 3 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 68` |

A top-down race against the clock on a city highway at night: a red sports car drives up a
four-lane road and must avoid the other traffic *(observed)*.

Program 0x12 is shared with 14 other games: [Robot War](056-robot-war.md), 30 Degree, [Cups Changing](058-cups-changing.md), Paopao, [West Cowboy](061-west-cowboy.md), Big Shot Checker, Happy Night, Bumper Balls, Sea Fight, [Track Racing](069-track-racing.md), Pocket Change, [Polar Slot Machine](081-polar-slot-machine.md), Brain Challenge, [Mini Soccer](083-mini-soccer.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 68 at 0x0C3BB9 calls **`highwayracing_main` (0x0CB587)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 1: game logic runs every frame.
- The twin case 168 at 0x0C3BC7 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "READY", then "GO!" on a chequered start line.
- HUD: **TIME 00:40** counting down at the bottom left, a progress bar along the bottom with a
  marker, and a round speedometer with a digital **km/h** readout at the bottom right.
- Holding A: 20 km/h at frame 180, 140 at 240, 300 km/h (the top speed seen) by frame 330.
- Traffic: blue cars, yellow trucks, a green-and-white tanker. Hitting a vehicle blows the
  player's car up in an orange explosion and the speed drops to 0 (frames 360, 510 and 780 in one
  run); the car then accelerates again from the same spot.
- When TIME reached 00:00 "GAME OVER" was shown and the game left to the menu (frame 1536 with
  `-c 68`). Reaching the end of the progress bar was not achieved.
- **Clock rate**: TIME fell 22 units in about 690 frames (39 at frame 210, 17 at frame 899), i.e.
  one unit per about 31 frames, twice as fast as one per second at 60 frames per second. See Open
  questions.

### Rules *(code, bank 1, seventh pass)*

- **Four courses** ([0x1628] 1–4), with TIME **0:40, 0:50, 1:00 and 1:10** at the start
  (`highwayracing_race_vars_init` 0x0AD074) and course lengths 0x40B0, 0x5370, 0x6630 and 0x78F0
  (`highwayracing_set_course_length` 0x0A04B3). Passing the finish line clears the course;
  after course 4 comes the final banner.
- **TIME** loses one unit every 31 calls of the timer, i.e. every 31 frames at this game's
  1-frame wait, so it runs about twice as fast as real seconds by the game's own code; at 0:00
  the game is over (`highwayracing_draw_timer` 0x098C0D).
- **Fuel** (the gauge at the right *inferred*): 15 at the start. One unit goes every 1 200 units
  of distance driven, one per crash into a car, and one per enemy shot that hits; at 0 the game
  is over (`highwayracing_fuel_use` 0x0ADF01, `highwayracing_check_traffic_crash` 0x0AD1CB,
  `highwayracing_shot_hit_player` 0x0ADB0E). At 3 or less the gauge blinks with a warning
  sound.
- **Items**: six are placed along each course. Kind 0 is a shield (enemy shots do no harm),
  kind 1 a gun, kinds 2–5 add 5, 10, 15 or 20 seconds of TIME (`highwayracing_item_pickup`
  0x0ADBEC, sfx 0x13).
- **Shooting**: while B is held the player's car fires a shot every 10 calls
  (`highwayracing_fire_repeat` 0x0ADECB, `highwayracing_player_fire` 0x0ADE12). Some traffic
  cars fire volleys of three shots at the player (`highwayracing_traffic_fire` 0x0A82E1, sfx
  0x5C). A shot destroys a traffic car or a road hazard.
- **Crashes**: hitting a car or a road hazard blows the player's car up and drops the speed to 0;
  driving resumes once no car overlaps it (`highwayracing_crash_recover` 0x0ADFC6). Two traffic
  cars that touch both explode.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to accelerate and B to shoot.

## Controls

| Button | Action |
|--------|--------|
| A | accelerate *(observed)* |
| Left / Right | change lane *(observed: the car moved to the left lane during Left)* |
| B (hold) | shoot, a shot every 10 frames *(code, 0x0ADECB)*. In the emulator B held at frames 700–760, and again at 300–600 with and without the gun flag [0x1635] poked to 1, never reached `highwayracing_player_fire`, so a further condition (probably the gun item) was not found *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

READY → GO! → race → GAME OVER → menu *(observed)*.

## Graphics

*(observed)* A dark asphalt road with dashed white lanes and street lights, pavements and the
roofs of buildings at both sides; small top-down vehicle sprites; a yellow-and-red speedometer.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 160–195 sample starts per 300 frames while the race ran.
Most started waves: 0x1EAC97, 0x1E0DB5, 0x1E5D17.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1).
- After GAME OVER the game exits on its own.

### Code map

*(code, bank 1; the six-state level frame shared with Elvish Boy, Forest Adventure, Magnet Boy
and Paper Planes)*

| Routine or RAM | Address | Role |
|---|---|---|
| `highwayracing_main` / `highwayracing_init` | 0x0CB587 / 0x0CB5B7 | per-frame handler / set-up on entry |
| `highwayracing_run_state` | 0x0CB61C | state switch (table 0xB804) |
| `highwayracing_setup_level` | 0x0A04E2 | state 0: builds the level |
| `highwayracing_level_intro` | 0x0988BC | state 1: READY / GO banner |
| `highwayracing_read_keys` | 0x0A07A2 | state 2: D-pad and buttons |
| `highwayracing_game_over_exit` | 0x09896A | state 3: GAME OVER → menu |
| `highwayracing_level_clear` / `highwayracing_all_clear_exit` | 0x0989EF / 0x098A6F | states 4 and 5: next level / final → menu |
| [0x1600] | RAM | state 0–5 |
| [0x1628] | RAM | course 1–4 |
| `highwayracing_race_vars_init` / `highwayracing_set_course_length` | 0x0AD074 / 0x0A04B3 | TIME, fuel, items off / course length |
| `highwayracing_draw_timer` | 0x098C0D | TIME − 1 every 31 frames; 0:00 → game over |
| `highwayracing_fuel_use` / `highwayracing_draw_fuel` | 0x0ADF01 / 0x098D73 | fuel − 1 per 1 200 distance / gauge with warning |
| `highwayracing_item_pickup` | 0x0ADBEC | shield, gun, +5/+10/+15/+20 s |
| `highwayracing_fire_repeat` / `highwayracing_player_fire` | 0x0ADECB / 0x0ADE12 | B held: a shot every 10 frames |
| `highwayracing_traffic_fire` / `highwayracing_shot_hit_player` | 0x0A82E1 / 0x0ADB0E | traffic volleys / a hit costs fuel unless shielded |
| `highwayracing_check_traffic_crash` / `highwayracing_hazard_hit` | 0x0AD1CB / 0x0AD9E2 | crashes |
| `highwayracing_check_finish` | 0x0ADF9F | past the finish line |
| [0x1632] / [0x1633] / [0x1634] / [0x1635] | RAM | speed 0–300 / fuel / shield / gun |

## Open questions

- What enables B's shots in play (the gun item is the likely condition, not confirmed).
- (Answered: TIME runs about twice as fast as real time by the game's own code, one unit per 31
  frames; there are four courses *(code)*.)
