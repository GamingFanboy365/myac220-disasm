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

### Driving and pick-ups

*(code, bank 1)*

- **Steering is relative to the car**, not absolute directions: Left/Right turn the heading
  [0x1605] one of 12 steps, once on the press and then every 10 game frames while held (every 5
  above speed 4) (`trackracing_player_input` 0x040DB6). The car moves along its heading by speed ×
  cos/sin, and the map scrolls with it (`trackracing_player_move` 0x043BEC,
  `trackracing_scroll_to_player` 0x04506F).
- **A** raises the speed [0x1606] by 1 every 15 game frames, up to 4, or up to 7 while the car's
  state [0x1611] is 1, 3, 4 or 5. **Down** lowers it to −2 (reverse), which is how to back away
  from a wall; Up is not read. With no key the speed falls back towards 0 every other frame.
- **Pick-ups** on the track are collected by touching them (within 8 pixels; sfx 7 and 0x13) and
  stored as the held item [0x16C1], drawn at the top right (`trackracing_check_pickups` 0x045D49,
  `trackracing_draw_held_item` 0x0466DF). **B** uses the held item: kinds 0 and 2 change the car's
  state [0x1611] (and so the top speed), kind 3 calls 0x046D91 with sfx 0x2F; then the slot is
  empty. Kind 3 fires a **homing missile** (`trackracing_missile_fire` 0x046D91, sixth and seventh
  passes; see below). Which icon is which kind was not checked in play.
- **Car states** *(sixth pass)*: each car (the player 0x1604, opponents 0x1617 + i × 0x13) has a
  state +0xD run by `trackracing_player_state_run` (0x0414D2): 0 normal; 1 **boost pad**, entered by
  driving over one of the race's pads within 19 pixels and in the right direction, 90 frames with
  an overlay under the car (`trackracing_pad_test` 0x0464D0, `trackracing_car_state_boost`
  0x04169B; that it is a speed boost is *(inferred)*); 2 an overlay around the car with sfx 0x4E for
  90 frames (*inferred*: the **shield** pick-up, `trackracing_car_state_shield` 0x0417C7); 3 a palette
  flash with sfx 0x5E for 90 frames (*inferred*: the **star** pick-up, `trackracing_car_state_star`
  0x0418F1); 4 and 5 boost plus shield or star; 6 a spin, sliding along the old heading while the
  car turns through all headings (*inferred*: spun out); 7 a crash with sfx 0xF; 8 driving over the
  finish line. The boosted states 1, 3, 4, 5 are the ones that raise the top speed to 7.
- **Missiles** *(seventh pass)*: the player's missile goes for a missile that is chasing the
  player, if there is one, else a random opponent; an opponent's goes for a random other car. Each
  missile turns toward its target every frame. A missile that reaches its car makes it crash
  (state 7) unless the car is in states 2–5; two missiles that meet destroy each other with an
  explosion and sfx 0x0F (`trackracing_missiles_steer` 0x046F33, `trackracing_missiles_update`
  0x047177). So the shield and star states protect against missiles.
- **Laps and rank.** A car in state 5 or below crossing the race's finish-line area enters state 8
  and its lap count +0x10 goes up (`trackracing_check_finish_line` 0x046AF1,
  `trackracing_car_state_finish_line` 0x042572); after the last lap the race ends, won or lost by
  the finishing order [0x1706]. The rank shown is from laps × 8000 + the distance along the track,
  sorted (`trackracing_compute_ranks` 0x047D62). A car that tries to cross the line from the wrong
  side is put back and stopped (`trackracing_line_guard` 0x04686F, *inferred*), and a blinking sign
  at the centre of the screen appears while the player's heading is wrong for the track sector
  (`trackracing_wrong_way_check` 0x043313; a wrong-way warning, *inferred*).
- **Opponents** drive at a random speed, steer toward the race's waypoints and back off walls
  (`trackracing_opponents_drive` 0x042B37, `trackracing_opponent_steer` 0x044CBC). Cars that touch
  are pushed apart (`trackracing_check_car_collisions` 0x044B7B, sfx 8).
- The count before the race blinks a sprite every 30 frames with sfx 0x0C and plays sfx 0x5F after
  frame 89; the race starts at frame 110 (`trackracing_start_count` 0x0406D7).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to accelerate, and describes a three-lap race in which the
first places matter.

## Controls

| Button | Action |
|--------|--------|
| Left / Right (car select) | change car *(observed)* |
| B (car select) | leave to the menu *(code, `trackracing_select_car_input` 0x040A41)* |
| A | choose car *(observed)*; accelerate in the race *(observed: the car moved while A was held; code: 0x040DB6)* |
| Left / Right (race) | turn the car (relative steering, 12 headings) *(code, 0x040DB6)* |
| Down (race) | slow down and reverse (speed down to −2) *(code)*; Up is not read *(code; Up holds did not free the car from the wall, observed)* |
| B (race) | use the held pick-up *(code)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

CHOOSE A CAR → LEVEL 01 → count → race *(observed)*. The end of a race was not reached in play.
In code a won race leads to the next LEVEL, and after the **fourth race** two final banners show
before the menu; a lost race shows a banner and then GAME OVER and the menu (no retry)
*(code, bank 1)*. Won or lost is decided by the finishing order [0x1706] after the last lap
(`trackracing_car_state_finish_line` 0x042572); which places count as a win was not traced.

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

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `trackracing_main` / `trackracing_init` | 0x040000 / 0x040086 | per-frame handler / set-up on entry (state 6) |
| `trackracing_select_car` / `_input` / `_draw` | 0x0409E3 / 0x040A41 / 0x040B3F | state 6: CHOOSE A CAR |
| `trackracing_setup_race` | 0x0400F8 | state 0: track and racers for the race |
| `trackracing_race_intro` | 0x04094F | state 1: LEVEL nn banner |
| `trackracing_start_count` | 0x0406D7 | state 7: 3, 2, 1, GO |
| `trackracing_play` | 0x040FE1 | state 2: one race frame |
| `trackracing_race_won` / `trackracing_all_clear_exit` | 0x040652 / 0x0407E6 | state 3: next race / state 4 after race 4 |
| `trackracing_race_lost` / `trackracing_game_over_exit` | 0x0408E6 / 0x040876 | states 8 and 5: lost → menu |
| [0x1601] / [0x1600] | RAM | screen state / frames in the state |
| [0x1602] | RAM | race (LEVEL), 4 races |
| [0x1650] | RAM | chosen car 0–3 |
| `trackracing_player_input` | 0x040DB6 | A, Down, Left/Right, B |
| `trackracing_player_move` | 0x043BEC | moves the car along its heading |
| `trackracing_race_update` | 0x047460 | scenery, opponents, collisions, pick-ups, map scroll, HUD |
| `trackracing_check_pickups` | 0x045D49 | pick-ups → held item |
| `trackracing_draw_rank` / `trackracing_draw_lap` | 0x0467B9 / 0x0467E0 | RANK and LAP digits |
| [0x1605] / [0x1606] | RAM | heading 1–12 / speed |
| [0x1611] | RAM | car state (boosted states raise the top speed) |
| [0x16C1] | RAM | held pick-up (−1 none) |
| [0x1613] / [0x1614] | RAM | rank / lap |
| `trackracing_player_state_run` / `trackracing_opponents_state_run` | 0x0414D2 / 0x04154B | car states 0–8 |
| `trackracing_car_state_normal` … `_finish_line` | 0x0415F8–0x042572 | normal, boost, shield, star, boost + shield, boost + star, spin, crash, finish line |
| `trackracing_check_pads` / `trackracing_pad_test` | 0x04629D / 0x0464D0 | boost pads per race |
| `trackracing_apply_pickup` | 0x045C70 | item → car state; item 3 fires a missile |
| `trackracing_missile_fire` / `_missiles_steer` / `_missiles_update` | 0x046D91 / 0x046F33 / 0x047177 | homing missiles (6 records at 0x16C4) |
| `trackracing_check_finish_line` / `trackracing_line_guard` | 0x046AF1 / 0x04686F | laps; no crossing from the wrong side |
| `trackracing_compute_ranks` / `trackracing_lap_weight` | 0x047D62 / 0x047EA8 | rank from laps × 8000 + progress |
| `trackracing_wrong_way_check` / `trackracing_draw_centre_sign` | 0x043313 / 0x04681F | blinking centre sign |
| `trackracing_opponents_drive` / `trackracing_opponent_steer` | 0x042B37 / 0x044CBC | computer cars |
| `trackracing_check_car_collisions` / `trackracing_car_wall_test` | 0x044B7B / 0x043D0C | car and wall contacts |
| `trackracing_draw_scenery` / `_draw_track_objects` / `_draw_pads` / `_draw_minimap` | 0x045121 / 0x0458A3 / 0x045EBF / 0x04671C | scenery, objects, pads, map markers |

## Open questions

- Which pick-up icon is which kind (the shield and star states are matched to the icons only by
  *inference*), and which finishing places win a race.
- (Answered: steering is relative to the car; pick-ups are held and used with B; kind 3 fires a
  homing missile *(code)*.)
