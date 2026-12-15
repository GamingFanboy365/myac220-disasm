# Motorboat

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 76 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → SPORT, entry 5 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 76` |

A top-down speedboat race: the player's orange boat (left half) and a green computer boat (right
half) race up two lanes split by a line of buoys, collecting items against the clock *(observed)*.

Program 0x42 is shared with 10 other games: [Swim](024-swim.md), [Balloon Boy](070-balloon-boy.md), [Crazy Fighter](071-crazy-fighter.md), Build Road, Castle Smasher, Escape The Trap, [Jumping Boy](075-jumping-boy.md), Puzzle Connection, [Rescue Pets](078-rescue-pets.md), Transmover. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 76 at 0x08E2E9 calls **`motorboat_main` (0x092416)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 1: game logic runs every frame.
- The twin case 176 at 0x08E2FA runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- **3, 2, 1, GO!**. HUD: **TIME 080** counting down in a green box at the top centre; a **SCORE**
  box on each side (player left, computer right) next to a tall striped gauge that fills with
  yellow and red as the boat speeds up.
- Lifebuoys line both banks. The water scrolls down. In the lanes: palm islands with whirlpools,
  grey rocks, green turtles, red-and-white chevron arrows (*inferred*: speed boosts), starfish and
  yellow fish.
- Picking up a starfish showed "20" and the player's score became 0020. The computer boat scored
  continuously (0240 by frame 2400 in the generic run).
- The clock runs at about real time (080 at frame 440, 067 at frame 1199).
- Without A held, the player's boat stays at the bottom while the green boat races away.
- The end of the race (time-out or finish) was not reached in play.
- *(code, bank 4)* The player's normal top speed is **280** (0x118); a boost raises it, and when
  the boost time runs out the top speed is set back to 280 (`motorboat_boost_timer` 0x03DCF9,
  sixth pass). Course objects: a boost (top speed 320 for 120 frames), a bump (speed − 64,
  pushed aside), a spin (speed halved; the speed then falls 4 a frame while spinning), a crash
  (speed 0, keys ignored for a while), and point pick-ups of +60, +40 and +20
  (`motorboat_player_touch` 0x03E0CB). The **winner is the first boat over the finish line**, not
  the one with more points (`motorboat_check_finish` 0x03FDD1). A win leads to the next race and
  after the **fourth race** an all-clear message; a loss gives GAME OVER and the menu.
- *(code, ninth pass)* The player's speed is kept within 0..0x140 (320, the boost top speed) and
  moves toward its target by at most 2 a frame (`motorboat_player_speed_limit` 0x03D7FB). Points
  are shown as number pop-ups that rise 6 pixels a step (`motorboat_draw_popups` 0x07C40C).
- *(code, eleventh pass)* **Computer boat.** It looks at the closest object ahead: it steers toward
  kinds 0–2 and 6 within 0x60 and away from the other kinds within 0x80
  (`motorboat_cpu_react_to_object` 0x03F3A2, `motorboat_cpu_steer_to_object` 0x03F459,
  `motorboat_cpu_dodge_object` 0x03F574); that kinds 0–2 and 6 are the good objects is *inferred*.
  Its position is kept relative to the player's from the difference of their speeds
  (`motorboat_cpu_relative_distance` 0x03E856), and it uses another object pool while it is far
  from the player.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to move and A to speed up, and describes steering round obstacles and
controlling speed as the key to winning.

## Controls

| Button | Action |
|--------|--------|
| A | speed up *(observed: the water scrolled and the gauge filled while A was held)*; with no key held the speed falls by 2 a frame *(code)* |
| B | slow down *(code, `motorboat_player_input` 0x03D156)* |
| Left / Right | steer *(observed: the boat turned and moved during Left at frames 700–760)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

3-2-1-GO! → race *(observed)*. In code: race number → count → race → win (next race; 4 races) or
lose (GAME OVER) → menu *(code)*. TIME [0x1608] goes down by one every [0x1611] frames while the
player has not finished, with a tick sound from 5 down; if it reaches 0 and the player did not
come first, the race ends with message 4, time up (`motorboat_update_time` 0x03CD61) *(code)*.

## Graphics

*(observed)* A bright blue rippled sea, a white-and-red buoy line, red-and-white lifebuoys along
the sides, small top-down boat and item sprites with wakes.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 86–102 sample starts per 300 frames throughout. The most
started waves (0x17EC0D, 0x184171, 0x1874C7, 0x18782D) and their counts are the same as in
[Crazy Fighter](071-crazy-fighter.md), so the two games probably play the same tune *(inferred)*.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1); the `main` case sets all three commit flags.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `motorboat_main` / `motorboat_init` | 0x092416 / 0x092351 | per-frame handler / set-up on entry (music 0x13) |
| `motorboat_setup` / `motorboat_init_screen` | 0x03CCDF / 0x07B5F8 | state 0: race variables, boats, course, HUD |
| `motorboat_messages` | 0x07B8B1 | state 1: race number, count, win, lose, game over, all clear |
| `motorboat_player_input` / `motorboat_accelerate` | 0x03D156 / 0x03D371 | A faster, B slower, Left/Right steer |
| `motorboat_move_player` | 0x03D511 | distance; finish line |
| `motorboat_player_touch` / `motorboat_cpu_touch` | 0x03E0CB / 0x03F84C | boost, bump, spin, crash, points |
| `motorboat_check_finish` | 0x03FDD1 | first boat over the line wins |
| `motorboat_cpu_react_to_object` / `_steer_to_object` / `_dodge_object` | 0x03F3A2 / 0x03F459 / 0x03F574 | computer boat: toward kinds 0–2, 6; away from the others |
| `motorboat_cpu_relative_distance` | 0x03E856 | computer boat's position relative to the player |
| `motorboat_boost_timer` | 0x03DCF9 | boost time [0x163A]; at 0 top speed [0x162E] back to 280 |
| `motorboat_player_speed_limit` / `motorboat_draw_popups` | 0x03D7FB / 0x07C40C | speed 0..0x140, ±2 a frame toward the target / points pop-ups |
| `motorboat_spawn_finish_object` | 0x03DF24 | once the player's distance reaches [0x160B]: an object of kind 0x0A (the finish line *inferred*) |
| `motorboat_animate_player` / `motorboat_player_pose` | 0x03D86D / 0x03D8FA | boat pose: still, straight, steering either way, spinning (seventh pass) |
| `motorboat_add_points` | 0x03FDFF | SCORE boxes |
| `motorboat_draw_player_speed` / `_draw_cpu_speed` | 0x07BE04 / 0x07BE46 | speed gauges |
| `motorboat_update_time` | 0x03CD61 | TIME; 0 before the finish → message 4 (time up) |
| [0x1606] / [0x1613] | RAM | state 0–2 / message 0–6 |
| [0x1608] / [0x1611] | RAM | TIME / frames per TIME step |
| [0x1607] / [0x1609] | RAM | race 0–3 / course length |
| 0x1620 / 0x1646 | RAM | player / computer boat records (+0x10 speed 0–320) |
| [0x160D] | RAM | first to finish (1 = player) |
| [0x1619] / [0x161A] | RAM | player / computer points |

## Open questions

- Which object kind is a rock, a turtle or a whirlpool (bump, spin or crash). (The winner is the
  first over the line; TIME at 000 before the finish ends the race with the time-up message
  *(code)*.)
