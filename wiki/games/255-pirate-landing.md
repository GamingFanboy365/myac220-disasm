# Pirate Landing (PIRATE LANDING)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 255 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → VENTURE, entry 15 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 255` |

A launch-and-upgrade game: each "day" a cannon on a raft fires a small boat out over the sea, the
distance and gold collected are counted, and between days a shop sells better ships, cannons,
masts and wheels. Program 0x21 also runs [Homeward Journey](031-homeward-journey.md),
[Minibee](053-minibee.md), [Cartoon Match](055-cartoon-match.md) and other Mini Games (Parking
Lot, Dogs, Rolling Box, Hare Fighter, Pool Party, Bubble Destroyer, Balloon Shooting, Maze
Combination, Precipice, Monkeys).

Code entry points *(code, bank 2)*: case 255 of the program's main switch, at 0x0803CF, calls
**`piratelanding_main` (0x053C99)**, then the frame wait with argument 2 (call at 0x0803DB).

## Gameplay

*(observed)*

- HUD: **DISTANCE** and a gold-coin count at top left; a parchment map at top right with a skull
  and crossbones, a dotted route from a cannon to a red X, and **DAY n**; a tall black gauge at
  the right edge (probably launch power *(inferred)*).
- Each day starts with "START". A grey cannon on a raft at the left fires a small wooden boat,
  which skims along the water. Floating coins, a spiked sea mine, a purple whale and a small green
  island were seen on the course.
- At the end of the run the screen fades and the **SHOP** parchment opens: **GOLD** at the top
  and four rows (**SHIP**, **CANNON**, **MAST**, **WHEEL**) of three items each, from plain to
  better-looking; a yellow arrow cursor; **CONTINUE** at the bottom.
- In the scripted run the totals rose to DISTANCE 12 and 6 gold over the first days and then
  stayed there; no item was bought.
- **The day number** is RAM 0x160D + 1. 0x160D only ever rises by 1, when CONTINUE is chosen in
  the shop *(code 0x053980, its only writer; observed 0 → 7 over 3 000 frames)*.
- **The font's 7 looks like a 4.** Day 7 (frame 2 625 in the explore run) reads "DAY 4": the
  game draws sprite character 0x1C + 7 = 0x23, an open-topped glyph that reads as a 4 at 1×
  *(observed in a sprite dump; the digit routine 0x06A185 computes 7 correctly)*. Probably the
  same on real hardware *(inferred)*.
- **Days 10 and up lose their tens digit** (10 shows "0", 11 "1"): the tens digit goes into
  sprite slot 91, which the map's route marker also uses every frame *(observed on a 5 000-frame
  run)*. A game bug, probably also on real hardware *(inferred)*.
- With no input the game reached the shop and stayed there.

## Controls

| Button | Action |
|--------|--------|
| A | launch / confirm in the shop *(observed: launches and CONTINUE followed A presses)*. Holding A makes the power [0x1631] bounce between 0 and 0x4A (the black gauge); releasing it fires *(code, `piratelanding_read_input` 0x053822)* |
| Up / Down | before the launch: cannon angle [0x1629], 0–12 *(code)* |
| Left / Right | in flight: steer value [0x168E] ±5, which turns the boat ([0x168D] clamped to ±0x1E) *(code; the meaning "spin" is inferred)* |
| D-pad | move the shop cursor *(observed)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

START → launch → SHOP → next day *(observed)*. What happens on reaching the X (a landing?) and
how many days there are were not seen in play.

In code *(bank 2)* the state [0x1600] is 0 day set-up, 1 flight, 2 messages (START, or the end
message), 3 landing (the boat slows, then fade-out), 4 shop set-up, 5 shop, 6 ending countdown, 7
ending scene. When the goal object (sea-object type 12) scrolls to x 0x140 the camera stops and the
ending follows: an end scene, a blinking message for 180 frames, then back to the menu
(`piratelanding_update_objects` 0x0525F8, `piratelanding_ending_init` 0x053BB4,
`piratelanding_end_msg_then_exit` 0x06A54F). So there is no fixed number of days: the voyage ends
when a flight reaches the goal *(code; that the goal object is the X on the map is inferred)*.
The goal object is placed only once the map marker [0x1671] has passed 0x4D: an off-screen object
becomes type 12 at x 0x7D00, and the other far-away objects except types 12–14 are cleared
(`piratelanding_place_goal` 0x052D5E) *(code)*.

*(code)* The boat hits a sea object when it comes within 0x13 pixels of it on both axes, and each
object can be hit only once (flag +0x18) (`piratelanding_check_object_hits` 0x052A57). The effect
depends on the object type (switch table 0x9BEF): the boat bounces, is pushed or is stopped, the
object may change type, and sfx 6 or 7 plays (`piratelanding_hit_object` 0x052910).

## Graphics

*(observed)* A bright sea and sky with clouds, the cannon raft at left, coins and obstacles on the
waves; the shop is a torn parchment with a dark wooden title plate and item icons in square
frames.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 130–160 sample starts per 500 frames during play. With
the emulator build that fixes the song-loop timing, a 2 700-frame run with no input started 75–103
samples per 300 frames from start to end, with no gap *(observed)*. Earlier builds stopped all
sound partway through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- Launch: the boat's angle comes from table 0x9B9A indexed by the cannon angle, its speed from the
  power scaled by the upgrade in [0x1669], split into x/y velocities with the sine/cosine routines
  *(code, `piratelanding_launch_boat` 0x053545)*. Flight uses 32-bit x/y with the camera speed
  [0x1635]; distance [0x160B] and gold [0x1606] are counted during the flight
  (`piratelanding_update_flight` 0x052F85).
- Upgrades *(code, `piratelanding_shop_buy_item` 0x06AA6D)*: buying an item the gold can pay for
  subtracts its price and sets the level in [0x1668] (ship), [0x1669], [0x166A] (mast) or [0x166B]
  (wheel); by the shop's row order [0x1669] is the cannon *(inferred)*. The mast adds a sprite to
  the boat; the wheel level sets the steer step to 3, 2 or 1 (`piratelanding_set_steer_by_wheel`
  0x0528EB). Prices are in the shop table at [0x165A] (filled by `piratelanding_shop_init` 0x06A941;
  the values were not read). The ship upgrade sets the boat's x acceleration in flight [0x1681]:
  −3 without it ([0x1668] = 0), −1 with it, so the upgraded boat loses speed more slowly
  (`piratelanding_set_boat_drag` 0x052A32) *(code, tenth pass; "slows" inferred from the sign)*.
- While the boat flies above the top of the screen (screen y ≤ 10), a grey boat marker is shown
  at the top centre (`piratelanding_draw_boat_marker` 0x05285E) *(code; observed, frames
  316–356)*.
- Six sea objects (stride 0x19 words at 0x1690) are respawned with a random type (rand(100)
  thresholds) when they leave the screen *(code, `piratelanding_random_object_type` 0x05256E)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `piratelanding_main` | 0x053C99 | per-frame handler |
| `piratelanding_day_reset` / `piratelanding_day_setup_screen` | 0x0533EA / 0x053773 | state 0 |
| `piratelanding_read_input` | 0x053822 | power, angle, steering |
| `piratelanding_launch_boat` | 0x053545 | launch velocity |
| `piratelanding_update_flight` | 0x052F85 | state 1 physics, distance and gold |
| `piratelanding_update_objects` | 0x0525F8 | sea objects; goal → ending |
| `piratelanding_place_goal` | 0x052D5E | goal object once the map marker passes 0x4D |
| `piratelanding_check_object_hits` / `piratelanding_hit_object` | 0x052A57 / 0x052910 | boat against sea objects (0x13 px), effect by type |
| `piratelanding_shop_input` / `piratelanding_shop_buy_item` | 0x053901 / 0x06AA6D | state 5 |
| [0x1600] / [0x1601] | RAM | state 0–7 / message sub-state |
| [0x1606]/[0x1607] | RAM | gold |
| [0x160B]/[0x160C] | RAM | distance |
| [0x160D] | RAM | day − 1 |
| [0x1629] / [0x1631] | RAM | cannon angle 0–12 / power 0–0x4A |
| [0x1668]–[0x166B] | RAM | upgrade levels |
| 0x1677 / 0x1690 | RAM | boat object / six sea objects |
| `piratelanding_set_boat_drag` / `piratelanding_draw_boat_marker` | 0x052A32 / 0x05285E | boat x drag by the ship upgrade / marker while the boat is off the top |

## Open questions

- The upgrade prices (table values not read), and whether the ship upgrade [0x1668] has effects
  besides the smaller drag in flight (partly answered *(code)*).
- How far the goal is in flights or days: it appears once [0x1671] passes 0x4D *(code, 0x052D5E)*,
  and the map marker steps at progress thresholds 4, 8, 13, 19, 28, … (`piratelanding_draw_map_marker`
  0x06A39D); how [0x1671] grows per flight was not followed.
