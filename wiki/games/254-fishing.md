# Fishing

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 254 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Main menu carousel, entry 10 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 354 (program 0x01, the menu, in bank 0) |
| Start the game directly | `myac220emu ROM -c 254` |
| Start at the settings screen | `myac220emu ROM -c 354` |

Lake fishing from a boat: pick a lure, cast, and land a quota of fish before the clock runs out.

Code entry points *(code, bank 2)*: same dispatcher as Trampoline (getter 0x085832, call site
0x080180, table at CPU 0x8194). Slot 254 lands on 0x0803BE, which calls **0x085AA0**
(per-frame routine) and then the frame wait 0x085C3C with argument **2**. The getter is read 125
times in 300 frames, i.e. about every second frame *(observed)*. Settings: slot 354 → 0x0A1916 →
**0x09993A** in bank 0.

## Gameplay

*(observed)*

1. "LEVEL 1" over a lakeside scene with a wooden house and a jetty.
2. **CHOOSE LURE**: a lure picture between yellow arrows (green, yellow and other lures seen).
3. The angler stands in a boat at the bottom of the screen. HUD: a distance bar labelled "YRDS"
   with a number that rises and falls, a vertical gauge at the right, a fish count "00/06" at
   bottom left and a clock starting at **04:00** at bottom right.
4. After the cast the view changes to an underwater scene with weeds and swimming fish; the lure
   and line are drawn, and the YRDS number counts the line in.
5. When the line is in, the game returns to the boat (the surface view), not to CHOOSE LURE; B
   there opens CHOOSE LURE. *(Re-checked: with A held from frame 850 the lure came home at frame
   1314 and the surface view showed "-- YRDS"; B at frame 1500 set the state to 6, CHOOSE LURE.
   An earlier note here said the game went back to CHOOSE LURE.)*

No fish was landed in the scripted runs (the count stayed 00/06). The clock counted about one
second per 66 emulated frames (04:00 → 03:35 between frames 350 and 2000).

### Rules

*(code, bank 2, fourth pass; RAM in the Code map)*

- **Six levels** ([0x1602] 0–5). The clock and the quota by level (`fishing_level_vars_init`
  0x00F86A, tables 0xE2C5 and 0xE2CB):

  | Level | 1 | 2 | 3 | 4 | 5 | 6 |
  |---|---|---|---|---|---|---|
  | Clock | 4:00 | 4:00 | 5:00 | 5:30 | 6:30 | 8:30 |
  | Fish to land | 6 | 8 | 10 | 12 | 14 | 16 |

  The observed 04:00 and 00/06 are level 1. When the landed count reaches the quota the next level
  follows (state 4), and after the sixth level the final message (state 5) and the menu
  (`fishing_return_to_boat` 0x067B33). When the clock reaches 0 the lose message (state 3) ends
  the game (`fishing_update_clock` 0x00FBC7).
- **Lures:** four ([0x1644] 0–3, Left/Right on CHOOSE LURE, `fishing_lure_menu` 0x067A51). Each
  lure attracts two of the four fish kinds; a fish of another kind never bites
  (`fishing_check_bite` 0x07835E, table 0xE2ED):

  | Lure | 0 | 1 | 2 | 3 |
  |---|---|---|---|---|
  | Fish kinds that bite | 0, 3 | 2, 3 | 0, 1 | 1, 2 |

- **The lake** has 12 fishing spots: 4 boat positions (the boat rows left and right) times 3
  depths of the view. At the start of a level each spot gets a random fish kind
  (`fishing_spots_init` 0x083AEC), and when the lure goes in the spot under it is filled with six
  fish placed at random (`fishing_pick_spot` 0x0810FE, `fishing_spawn_fish` 0x0811A8). Which spot
  holds which kind of fish is therefore new each level *(inferred: the kinds per spot come from
  `fishing_spots_init`, the six fish from `fishing_spawn_fish`)*.
- **On the boat:** Left/Right row the boat (both views scroll by 1, sfx 0x69); A starts the cast
  gauge, which runs up and down (YRDS about 1–34); **Up throws** (sfx 0x66), and the lure lands at
  the distance shown; B goes back to CHOOSE LURE (`fishing_row_and_aim` 0x00FEB0,
  `fishing_cast_step` 0x00FF31). *(observed: A at frame 500 started the gauge, which then ran up
  and down without a throw; A pressed again at 700 and 900 did not throw; Up at frame 700 threw
  it (gauge state 3 at frame 701) and the underwater view followed at frame 764.)*
- **Underwater:** the lure sinks; once it is below a set depth, A or Up starts reeling. Holding A
  reels in (sfx 0x6A). Up, at most every 16 frames, jerks the lure 10 pixels up and back and gives
  another chance of a bite (`fishing_lure_reel` 0x067ED1). A fish of a suitable kind that touches
  the line near the lure bites (sfx 0x67). When the lure comes home without a fish, play goes
  back to the boat.
- **Fighting a fish:** the vertical gauge at the right is the **line tension** [0x1AC1] (0–0x81).
  Holding A raises it by the fish's pull, releasing A lowers it by 1 a frame. Outside the range
  0x24–0x63 a count runs (sfx 0x30 every 30 frames); after 60 frames the fish escapes (state 7).
  At 0x23 or less with A released the fish swims off with the lure. When the fish is reeled home
  it is landed: a panel shows it (sprite 0xFE, frame = fish kind) for 90 frames, or until B, and
  the landed count goes up by one (`fishing_fight_fish` 0x067FB4, `fishing_catch_screen`
  0x0685A0, `fishing_draw_catch_panel` 0x068685, `fishing_catch_skip` 0x0687EF).

### Fish, bubbles and water *(code, bank 2, tenth pass)*

- **Fish movement** (`fishing_fish_move` 0x077FE4): a fish's state 0–6 or 0xF swims left, 7–0xE
  right; states 1/2/9/0xA rise to the fish's upper limit and 4/5/0xC/0xD sink to its lower limit.
  A fish leaving at x < −0x96 turns right, at x > 0x28A turns left.
- **Speed** (`fishing_fish_set_speed` 0x07819D): swim period and speed come from per-kind tables
  (turning states use another table). A hooked fish stops moving and its animation runs twice as
  fast.
- **Bubbles** (`fishing_update_bubbles` 0x06881B): underwater, up to 3 bubbles rise 1 pixel a
  step; a new one starts 30 % of the time at a random spot *(code; observed: missing when the
  routine is patched out)*.
- **Lake surface** (`fishing_draw_lake_water` 0x082710): the animated water is one sprite at y 146
  that scrolls with the view *(code; observed)*.
- **Cast marker** (`fishing_draw_cast_lure` 0x00FA2E): right after the cast a small lure sprite
  marks where the line meets the water, offset by the character *(observed, frames 583–589)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | change lure on CHOOSE LURE *(observed)*; row the boat *(code)* |
| A | confirm the lure *(observed)*; start the cast gauge *(observed)*; reel in, and raise the line tension while a fish is hooked *(code)* |
| Up | **throw** while the cast gauge runs *(observed)*; jerk the lure underwater *(code)* |
| B | on the boat: back to CHOOSE LURE *(observed)*; ends the landed-fish panel early *(code)*. B does not leave CHOOSE LURE *(observed)* |
| Down | no effect found *(code: latched by `fishing_read_keys` 0x084EAF; none of the play routines named so far reads it)* |

## Settings screen

Title "FISHING SETTINGS" *(observed)*: **CHOOSE CHARACTER**, two figures (a fair-haired boy and a
girl with a coloured cap, the same two figures as on the Trampoline screen). The girl was the
angler drawn after that character was chosen. A starts the game.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x09A2DD (bank 0);
the game reads RAM 0x0001 at 0x085A7D (bank 2). Same marker scheme as Tennis.

## Screens and modes

Settings → LEVEL 1 → CHOOSE LURE → surface view → underwater view → surface view *(observed)*.
A landed fish, level 2 and time-out were not reached in play.

In code *(bank 2, `fishing_run_state` 0x085B3F)* the state [0x1600] is 0 level set-up, 1 LEVEL
banner, 2 and 6 play (one input routine, sub_084EAF), 3 lose message (sound 15, then the menu), 4
level clear (sound 12, next level), 5 final message (then the menu) and 7 catch message (sound
0x51; the fish got away: the fish and lure variables 0x1AB1–0x1AC2 are reset and play goes on).
States 3–5 are described under Rules. The settings block's word 2 (the character) is copied
to [0x1642] (`fishing_read_settings` 0x085A68).

## Graphics

*(observed)* A painted lakeside background (house, jetty, trees, mountains, sky) for the surface
view; an underwater background with weeds; sprites for the angler and boat, fish, lure and line,
and the HUD. The CHOOSE LURE box is drawn over a darkened surface view.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 254`, A pressed every 40 frames from
frame 200, with short Left, Right and Up holds) recorded 435 distinct sprite images (2-bpp 24, 4-bpp
49, 6-bpp 362; most common sizes 64×32 (85), 64×64 (65), 32×16 (55)), 7 layer images and no
meta-sprites. The run starts the game directly, so it covers only the screens reached with that
input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Continuous background music (many repeating samples
from frame 14, for example waves 0x149EA9, 0x150DD1, 0x14EB99), with effects for the lure choice
(0x09AC04), the cast and the reel.

## Unused content

None found yet. Checked: both characters are selectable; several lures can be cycled. Surface
phase 2 of [0x1AB1] is an empty case that nothing sets (`fishing_surface_phase2_stub` 0x00FF94)
*(code, tenth pass)*: a compiler or template leftover with nothing in it, not content.

## Notes for ports

- Logic at 30 Hz (wait argument 2).
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378.

### Code map

*(code; settings in bank 0, game in bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `fishing_settings` | 0x09993A (bank 0) | settings screen (catalog 354) |
| `fishing_settings_write_handoff` | 0x09A2C9 (bank 0) | writes the block at RAM 0 |
| `fishing_main` | 0x085AA0 | per-frame handler |
| `fishing_read_settings` | 0x085A68 | block word 2 → [0x1642] |
| `fishing_run_state` | 0x085B3F | switch on the state |
| `fishing_level_banner` | 0x082755 | state 1 |
| `fishing_msg_fish_escaped` | 0x08294C | state 7: the fish got away (was named `fishing_msg_catch`) |
| `fishing_level_vars_init` | 0x00F86A | clock and quota by level |
| `fishing_update_clock` | 0x00FBC7 | 30 game frames a second; at 0 the lose message |
| `fishing_row_and_aim` / `fishing_cast_step` | 0x00FEB0 / 0x00FF31 | boat: row, A gauge, Up throw, B lure menu |
| `fishing_lure_menu` / `fishing_return_to_boat` | 0x067A51 / 0x067B33 | CHOOSE LURE; back to the boat, level end test |
| `fishing_lure_reel` / `fishing_fight_fish` | 0x067ED1 / 0x067FB4 | reeling and jerking; line tension fight |
| `fishing_check_bite` | 0x07835E | lure–fish kind table 0xE2ED |
| `fishing_spots_init` / `fishing_spawn_fish` | 0x083AEC / 0x0811A8 | 12 spots; six fish per spot |
| `fishing_catch_screen` / `fishing_draw_catch_panel` | 0x0685A0 / 0x068685 | landed fish panel, count + 1 |
| `fishing_read_keys` | 0x084EAF | key latches 0x177B–0x1781 (0x1781 = Up newly pressed) |
| `fishing_msg_level_clear` / `fishing_msg_lose_then_exit` | 0x082869 / 0x0827EF | states 4 / 3 |
| [0x1600] | RAM | state 0–7 |
| [0x1601] | RAM | frame counter |
| [0x1602] | RAM | level, 0-based |
| [0x1642] | RAM | character from the settings |
| 0x1AB1–0x1AC2 | RAM | current fish and lure; [0x1AB1] surface phase, [0x1AC0] gauge state, [0x1ABE] yards, [0x1AC1] line tension |
| [0x1AC3] / [0x1AC5] / [0x1AC6] | RAM | clock in seconds / quota / fish landed |
| [0x1643] / [0x1785] | RAM | view (0 surface, 1 underwater) / lure phase (0 sinking, 1 reeling, 2 fish hooked) |
| `fishing_fish_move` / `fishing_fish_set_speed` | 0x077FE4 / 0x07819D | fish swim states, turning at the edges / per-kind speed, hooked fish |
| `fishing_update_bubbles` / `fishing_draw_lake_water` / `fishing_draw_cast_lure` | 0x06881B / 0x082710 / 0x00FA2E | bubbles / lake surface sprite / cast marker |
| `fishing_surface_phase2_stub` | 0x00FF94 | surface phase 2 of [0x1AB1]: an empty case that nothing selects |

## Open questions

- What the four fish kinds look like and which fish pictures go with which kinds.
- (Answered: four lures, each for two fish kinds; the vertical gauge is the line tension; later
  levels have longer clocks and higher quotas, see Rules.)
