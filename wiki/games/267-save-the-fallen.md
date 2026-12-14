# Save The Fallen

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 267 |
| Program ID | 0x22 |
| Flash bank | 2 |
| Menu path | Mini Game → ACTION, entry 19 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 267` |

A war rescue game on a snowy mountainside: the soldier leaves a field-hospital tent while shells
and rockets rain down *(observed)*.

Program 0x22 is shared with 7 other games: Chess, Eat Bean, [Tanks PK](262-tanks-pk.md), Palace Guardian, Nimble Stone, [Space Sword](265-space-sword.md), Bombman. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 267 at 0x080459 calls **`savethefallen_main` (0x040000)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 367 at 0x080467 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 01". HUD: **LEVEL 1** with a green bar at the top left, **TIME 01:30** counting down in
  the middle and **SCORE 0000** at the top right.
- At the left stands a green tent with a red cross. Soldiers in green crouch on the rocks.
  Rockets fly in from the sky and burst on the ground.
- The green bar got shorter after the explosions (by frame 2200): it is the soldier's health
  (*code*: the bar is sprite 0x6B drawn with frame = health [0x162D], `savethefallen_draw_health_bar`
  0x040B93).
- From about frame 2200 the view scrolled right, showing a cliff, barrels and pine trees.
- The clock runs at about real time (01:22 at frame 700, 00:50 at frame 2600). The score stayed at
  0 and the time-out was not reached.

### Rules

*(code, bank 2, fourth pass)*

- **Health** [0x162D] starts at **20** each level (`savethefallen_player_init` 0x040DB9).
- **Shells:** a falling shell that reaches the soldier costs health by the shell's kind (table
  0xBFF3), explodes and knocks the soldier down (`savethefallen_check_shell_hit` 0x0428FC).
- **Ground hazards:** touching one (a count per level, table 0xBF3E) removes it with an explosion
  (sfx 0x18), costs **10** health and knocks the soldier down
  (`savethefallen_check_hazard_touch` 0x04223A; that they are mines is *inferred*).
- **Shooting:** up to **15** of the soldier's bullets can be in flight (sfx 0x3F;
  `savethefallen_fire_bullet` 0x0416C3). A bullet that meets a shell destroys it and scores
  (`savethefallen_bullets_vs_shells` 0x042799), so the weapon stops the shells as the Denver
  overview says. The score is shown with three digits and capped at **999**
  (`savethefallen_draw_score` 0x040AEE).
- **Pick-ups** (taken while walking, sfx 0x3B; `savethefallen_check_pickup` 0x042006, amounts
  from 0xC004):

  | Kind | Effect |
  |---|---|
  | 0 | sets [0x1622] = 1, which switches the bullets to another sprite set (`savethefallen_bullet_type` 0x041831 adds 8 to the kind only while [0x1622] is 0; what the new bullets do differently was not traced) |
  | 1 | health +10 (at most 20) |
  | 2 | time +30 s |
  | 3 | score +20 |

- *(eighth pass)* **Wounded soldiers** are of two kinds per level (lists 0x1694 and 0x16A0). The
  player, empty-handed and walking or standing, picks one up within 20 × 8 px (sfx 0x47) and
  carries one at a time ([0x1624] = 1 or 2) (`savethefallen_pick_up_soldier_a` 0x041BEA / `_b`
  0x041E29).
- *(eighth pass)* **Moving.** The D-pad sets seven facings including diagonals and walks at ±3; B
  jumps (y speed −5) from walking or standing; A fires, again every 8 frames while held
  (`savethefallen_read_input` 0x04041D). A jump lands on the level's platforms (list of y and x
  range) when crossed from above (`savethefallen_player_land` 0x0414FE).
- *(eighth pass)* **Barrier.** Levels 2 and 4 have a three-part barrier that blocks the way
  (`savethefallen_barrier_init` 0x042A01, `savethefallen_player_move` 0x041197) until the player
  comes within 8 px across and 25 px above its third part, the switch, which opens it
  (`savethefallen_check_barrier_switch` 0x042BB5).
- **HUD:** one small icon per rescued soldier is drawn under the health bar
  (`savethefallen_draw_rescued_icons` 0x040C81).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to jump and B to shoot, and describes carrying all the
wounded soldiers back to camp under artillery fire; the player's weapon can stop the shells, and
the game ends when health runs out.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | shoot; held, a shot every 8 frames *(code, 0x04041D; observed: A at frame 500 reached `savethefallen_fire_bullet` at frame 501 and the player state [0x1623] did not go to 0)* |
| B | jump *(code; observed: B at frame 500 set the state [0x1623] to 0, jumping, at 0x040801)*. The Denver overview gives these two the other way round; the code and the emulator agree on A shoot, B jump. |
| Up / Down | with Left/Right, diagonal facings for the gun *(code)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 01 → play *(observed)*.

In code the state [0x1601] is 0 level set-up, 1 LEVEL banner (90 frames), 2 play, 3 level clear,
4 all clear (back to the menu), 5 game over (back to the menu), 6 time up, 7 player down. Time-up
(state 6) leads through 7 to 5, so running out of time ends the game; so does the player's damage
reaching 15 *(code, bank 2, `savethefallen_tick_timer` 0x040A96, `savethefallen_msg_player_down`
0x0408F3)*. After level 6 the all-clear message ends the game: there are **6 levels**
*(code, `savethefallen_level_clear` 0x04039C)*.

## Graphics

*(observed)* Snowy grey rocks, bare trees and blue mountains under a bright sky; small soldier
sprites, large orange explosions, rockets with flame trails.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 81–110 sample starts per 300 frames to frame 2100. Most
started waves: 0x148BBF, 0x14F495, 0x148CD1.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).
- Delivering a soldier: when the carried soldier is within 5 pixels of the camp's x position
  (per-level table at 0xBC8E) the rescued count [0x16E8] goes up with sound 0x46; when it reaches
  the level's target (table at 0xBFE8) the level is cleared *(code, `savethefallen_check_soldier_delivered`
  0x041928)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `savethefallen_main` | 0x040000 | per-frame handler |
| `savethefallen_level_setup` | 0x0400CE | state 0: map, scroll limit and camp position from tables 0xBC81/0xBC87/0xBC8E |
| `savethefallen_play` | 0x040361 | state 2: player, soldiers, shells, camp, HUD, scroll |
| `savethefallen_tick_timer` | 0x040A96 | clock; 0 → state 6 |
| `savethefallen_check_soldier_delivered` | 0x041928 | rescue count, level clear |
| `savethefallen_level_clear` | 0x04039C | state 3; after level 6 → state 4 |
| [0x1600] | RAM | frame counter |
| [0x1601] | RAM | state 0–7 |
| [0x1602] | RAM | level, 0-based (6 levels) |
| [0x1607] | RAM | clock in seconds |
| [0x16E8] | RAM | soldiers rescued this level |
| [0x162D] / [0x1603] | RAM | health (20) / score (at most 999) |
| [0x1623] | RAM | player state (0 jump, 1 walk, 2 knocked down, 3 stand; table 0xC027) |
| `savethefallen_read_input` | 0x04041D | D-pad facings and walk, A fire, B jump |
| `savethefallen_player_move` / `savethefallen_player_land` | 0x041197 / 0x0414FE | move, barrier stop, camera / land on platforms |
| `savethefallen_pick_up_soldier_a` / `_b` | 0x041BEA / 0x041E29 | pick up a wounded soldier of either kind |
| `savethefallen_barrier_init` / `savethefallen_check_barrier_switch` | 0x042A01 / 0x042BB5 | barrier on levels 2 and 4 / switch opens it |
| `savethefallen_bullet_type` | 0x041831 | bullet sprite by facing and pick-up kind 0 |
| [0x1624] / [0x16F7] | RAM | carried soldier (0 none, 1/2 kind) / barrier (4 closed, 5 open) |
| `savethefallen_check_shell_hit` / `savethefallen_check_hazard_touch` | 0x0428FC / 0x04223A | shell and hazard damage |
| `savethefallen_fire_bullet` / `savethefallen_bullets_vs_shells` | 0x0416C3 / 0x042799 | 15 bullets; shells shot down |
| `savethefallen_check_pickup` | 0x042006 | pick-up kinds 0–3 |
| `savethefallen_draw_health_bar` / `savethefallen_draw_rescued_icons` | 0x040B93 / 0x040C81 | HUD |

## Open questions

- What scores besides shells and pick-ups. (Answered: a soldier is picked up by walking or
  standing within 20 × 8 px of them; dropping happens automatically near the camp *(code)*.)
- What the second bullet set from pick-up kind 0 does, and how health running out leads to the player-down
  state: the knocked-down animation (0x04103B) ends with state 7 when [0x1632] is set, and
  `savethefallen_check_shell_hit` sets [0x1632]; the exact rule was not followed.
- How many points a destroyed shell gives.
