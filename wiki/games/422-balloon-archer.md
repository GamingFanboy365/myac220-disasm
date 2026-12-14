# Balloon Archer

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 422 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → SPORT, entry 19 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 422` |

An archery puzzle: an owl on a floating islet shoots arrows at a large figure made of pink
balloons, with a limited number of arrows per level *(observed)*.

Program 0x51 is shared with 9 other games: Air Defense, [Balance Ball](421-balance-ball.md), Bubble Shooter, Button Jumper, Colorful Box, [Dudu Rush](426-dudu-rush.md), Earn Stars, [Earth Shaker](428-earth-shaker.md), Cylinders. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 5)*:

- `main` case 422 at 0x08FB9D calls **`balloonarcher_main` (0x0959C0)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x027FAB) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 522 at 0x08FBAB runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- **Select Level**: 18 square buttons, 01–18, in three rows over a pale landscape. A on 01
  started level 1.
- "Level 01". The balloons form a big numeral "2" on the right of the sky. HUD at the bottom:
  **Level 01**, a normal-arrow icon with a count (**9**), two special-arrow icons (a zigzag
  arrow and a round one, both **0**), and a balloon counter **000/032**.
- An arrow flies in a curve; balloons it touches pop. After two hits the counter showed
  002/032. Each shot took one from the arrow count (9 → 3 by frame 1500).
- An earlier run noted that the game went back to **Select Level** when the arrows ran out (frame
  1600). That does not match the code, and a new run did not repeat it: with A pressed every 120
  frames, the last arrow was gone at frame 1 490 with 6 of 32 balloons popped; **Try Again**
  appeared, the screen faded, and **Level 01** started again with 9 arrows and 000/032
  (play state [0x1601] 2 → 4 at frame 1 490 → 0 at 1 689 → 2 at 1 891) *(observed)*. B in play
  is what returns to Select Level *(code, see Rules)*, so the earlier run probably pressed B
  *(inferred)*. B on Select Level left the game for the main menu (`bank 5 -> 0 … game=0000` at
  frame 1632 with `-c 422`) *(observed)*.

### Rules

*(code, bank 5)*

- **18 levels** ([0x1603] 1–18). Modes [0x1600]: 0 Select Level, 1 play, 2 exit. Play states
  [0x1601]: 0 level set-up, 1 Level banner, 2 play, 3 level clear, 4 level failed, 5 all clear.
- Select Level: Left/Right step the level by 1, Up/Down by 6 (one row of the 6 × 3 grid), A
  plays, B exits (`balloonarcher_level_select_input` 0x094796). All 18 levels can be chosen.
- In play, A pressed, held and released drive the bow (`balloonarcher_bow_action` 0x0495EA), the
  D-pad turns the aim, and **B goes back to Select Level** (`balloonarcher_play_input` 0x048C84).
- The level ends when no arrow of any kind is left and none is in flight. If the balloons popped
  reach the number needed, the level is cleared (play state 3: sfx 0x14, message sprite 0x36 for
  90 frames, then the next level); otherwise it failed (play state 4: sfx 0x16, message sprite 0x34,
  "Try Again", for 90 frames, then **the same level again**) (`balloonarcher_check_level_end`
  0x08F1B3, `balloonarcher_level_clear` 0x08EDD0, `balloonarcher_level_failed` 0x08EEAB).
- **Arrows and balloons** *(sixth pass)*: the archer record 0x1614 holds three arrow stocks
  ([+8], [+9], [+0xA]) set per level from tables 0x915E/0x9177 (`balloonarcher_init_archer`
  0x048D72); the bow uses kind 3 while its stock lasts, then 2, then 1
  (`balloonarcher_pick_arrow_kind` 0x049D66). The number needed comes from the table at 0x9E3B by
  level (`balloonarcher_load_level` 0x048B88). Up to 10 arrows can fly at once: the free-record
  search in `balloonarcher_fire_arrow` (0x04973D) runs over records 0–9 (bound at 0x049752), 0x0E
  words each from 0x1625. (An earlier version of this page said 9.)
- **Arrow flight** *(ninth pass)*: while A is held the power swings between 0x96 and 0x1F4
  (`balloonarcher_update_archer` 0x049478); on release the arrow's speed comes from the power,
  split by the aim angle, with gravity step 7 (`balloonarcher_fire_arrow` 0x04973D). Each frame
  gravity is added to the y speed and the arrow's picture turns to its flight direction; it is
  freed once out of the field (`balloonarcher_move_arrows` 0x0498FC). The D-pad turns the aim by
  up to 5 degrees a step; the archer faces right or left as the aim passes 90 / 270 degrees
  (0x049478).
- **Moving balloons**: on level 3 the balloons run round three nested rectangles, on level 4 round
  one, 2 pixels a frame (`balloonarcher_level3_move_balloons` 0x04AF1B,
  `balloonarcher_level4_move_balloons` 0x04B200).
- **Walls** that bounce arrows (sfx 0x11): level 8 two small boxes, level 9 a diamond of four
  slanted walls, level 10 one slanted wall, levels 12 and 13 a tall thin box on the right, level
  15 a V of two slanted walls, level 16 a floor and a right-hand wall (`balloonarcher_walls_level8`
  0x04C8E0 … `balloonarcher_walls_level16` 0x04CC4C; bounces in
  `balloonarcher_arrow_vs_walls_blocks` 0x04A45B and `balloonarcher_arrow_vs_slanted_walls`
  0x04C356).
- **Blocks** (`balloonarcher_arrow_hits_block` 0x04BB3D) have four states: state 3 stops the arrow
  (sfx 0x0F); states 1 and 2 break with one hit (sfx 0x10); state 0 cracks to state 1 and takes the
  arrow, so it needs two hits. On level 7 the blue ice blocks round the archer are state 3 and the
  brown wooden ones state 2 *(observed by the naming pass)*.
- **Hitting a balloon** (`balloonarcher_hit_balloon` 0x04B83E, 11 kinds): **bomb balloons throw 8
  shards** that fly outward and can pop more balloons (`balloonarcher_spawn_shard` 0x04AD5F;
  that shards pop balloons is *(inferred)*); other kinds pop or change picture. Each hit lowers
  the balloons left [0x1607] and adds one to the popped count, which is capped at **999**
  (`balloonarcher_add_popped` 0x0948A4); sfx 0x12, 0x13 or 0x0E.
- After level 18 play state 5 blinks message sprite 0x35 for 90 frames and the game exits
  (`balloonarcher_all_clear` 0x08EE41).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to change the firing direction and A held to set and released to
shoot, and describes popping balloons with few arrows, using special bombs and heavy balls and
controlling the arc of the shot.

## Controls

| Button | Action |
|--------|--------|
| D-pad | change the aim *(from the Denver overview; the bow was seen at several angles; code: `balloonarcher_play_input` 0x048C84)* |
| A (hold, release) | set power and shoot *(from the Denver overview; shots followed A presses)* |
| B (in play) | back to Select Level *(code, 0x048C84)* |
| A / B (Select Level) | start a level / leave the game *(observed)* |
| D-pad (Select Level) | Left/Right ±1, Up/Down ±6 *(code, 0x094796)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Select Level → Level 01 → shooting → (arrows used up, too few balloons) Try Again → Level 01 *(observed)*. Cleared → next level; after level 18 the all-clear message and the exit; B in play → Select Level → B → main menu *(code; the last step observed)*.

## Graphics

*(observed)* A bright sky over green hills, a small floating island with the owl, dense
clusters of glossy pink balloons; a blue-and-orange HUD strip.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 37–65 sample starts per 300 frames while the game ran. Most
started waves: 0x19838E, 0x1C8EA2, 0x19C05E.

## Unused content

None found. The levels are not locked: the select input accepts all 18 *(code)*.

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `balloonarcher_main` | 0x0959C0 | per-frame handler |
| `balloonarcher_level_select` | 0x09474E | mode 0: Select Level |
| `balloonarcher_level_select_input` | 0x094796 | cursor, A plays, B exits |
| `balloonarcher_play` | 0x048AFE | mode 1: switch on the play state (table 0x9E94) |
| `balloonarcher_level_setup` | 0x08ECD8 | play state 0: maps, balloons, arrows |
| `balloonarcher_level_banner` | 0x08ED22 | play state 1: "Level nn" for 90 frames |
| `balloonarcher_play_input` | 0x048C84 | A drives the bow, D-pad aims, B to Select Level |
| `balloonarcher_bow_action` | 0x0495EA | draws and shoots the arrow, one less of its kind |
| `balloonarcher_check_level_end` | 0x08F1B3 | clear or fail when the arrows are gone |
| `balloonarcher_level_clear` / `_level_failed` / `_all_clear` | 0x08EDD0 / 0x08EEAB / 0x08EE41 | play states 3 / 4 / 5 |
| `balloonarcher_exit` | 0x08F27C | mode 2: exit to the catalog |
| [0x1600] | RAM | mode |
| [0x1601] | RAM | play state |
| [0x1603] | RAM | level 1–18 |
| `balloonarcher_load_level` / `balloonarcher_init_archer` / `balloonarcher_load_balloons` | 0x048B88 / 0x048D72 / 0x048DF5 | needed count, arrow stocks, the level's balloons |
| `balloonarcher_pick_arrow_kind` | 0x049D66 | kind 3, then 2, then 1 |
| `balloonarcher_update_arrows` / `balloonarcher_arrow_hit_balloons` | 0x049E3E / 0x04A082 | 10 arrow records at 0x1625 |
| `balloonarcher_update_archer` / `balloonarcher_fire_arrow` / `balloonarcher_move_arrows` | 0x049478 / 0x04973D / 0x0498FC | aim and power swing / launch / gravity flight |
| `balloonarcher_level3_move_balloons` / `balloonarcher_level4_move_balloons` | 0x04AF1B / 0x04B200 | balloons on rectangular tracks |
| `balloonarcher_walls_level8` … `_level16` | 0x04C8E0 … 0x04CC4C | per-level walls (8, 9, 10, 12, 13, 15, 16) |
| `balloonarcher_arrow_vs_walls_blocks` / `balloonarcher_arrow_vs_slanted_walls` | 0x04A45B / 0x04C356 | bounces, block hits |
| `balloonarcher_arrow_hits_block` | 0x04BB3D | block states 0–3 |
| `balloonarcher_hit_balloon` | 0x04B83E | by balloon kind; bombs throw 8 shards |
| `balloonarcher_spawn_shard` / `balloonarcher_update_shards` | 0x04AD5F / 0x04ADFC | 24 shard records at 0x1A6C |
| `balloonarcher_add_popped` | 0x0948A4 | popped count, at most 999 |
| `balloonarcher_draw_hud` / `balloonarcher_draw_level_label` | 0x08EFA4 / 0x08EF1C | arrow stocks, popped / needed; Level |
| [0x1607] / [0x1612] | RAM | balloons left / popped |
| 0x1614 | RAM | archer record (+8/+9/+0xA arrow stocks, +0xE kind in use) |

## Open questions

- How are the special arrows earned? (Levels 3 and 4 have moving balloons and levels 8–16 have
  walls *(code)*; whether every level has its own figure was not checked.) What sets the
  number of balloons needed (the whole figure or part of it)?
