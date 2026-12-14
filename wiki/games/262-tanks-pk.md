# Tanks PK

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 262 |
| Program ID | 0x22 |
| Flash bank | 2 |
| Menu path | Mini Game → SPORT, entry 15 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 262` |

A side-view artillery duel: the player's red rocket truck (1P) and a green tank (COM) stand on
either side of a blue watchtower in an industrial yard and shell each other in turns *(observed)*.

Program 0x22 is shared with 7 other games: Chess, Eat Bean, Palace Guardian, Nimble Stone, [Space Sword](265-space-sword.md), Bombman, [Save The Fallen](267-save-the-fallen.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 262 at 0x0803E8 calls **`tankspk_main` (0x085F02)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 362 at 0x0803F9 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **1P** with a red health bar at the top left, **STAGE 1** in the middle, **COM** with a red
  bar at the top right.
- The field is wider than the screen: yellow hazard barrels, crates, STOP signs, a railing and a
  tall blue tower with a flag between the two vehicles. The view pans between them at each turn.
- On the player's turn a curved grey aiming gauge appears in front of the truck; a marker runs up
  and down it (the angle). After A a vertical power meter appears and fills and empties; a second
  A fires *(observed: A at frame 760 brought up the angle gauge, A at frame 900 the power meter;
  a third press was not given in that test)*.
- In the generic run shells (black balls) flew across, a white smoke burst hit the tower, and a
  supply crate with an eye symbol dropped on a parachute (frame 2400).
- Neither bar was emptied in 2 700 frames.

### Rules

*(code, bank 2, fourth pass)*

- **Health:** both vehicles start a stage with **12** health, drawn as the 1P and COM bars
  (`tankspk_player_setup` 0x07D8AD, `tankspk_com_setup` 0x078EC6).
- **Turns** alternate ([0x1618]: 0 the player, 1 the computer). On the player's turn Left/Right
  drive the vehicle 2 pixels a frame (sfx 0x37) and the view follows; A starts the aim
  (`tankspk_player_move` 0x083691). Then the angle marker runs on the curved gauge (positions
  0–14), and the power meter; the second A fires (sfx 0x33; `tankspk_player_fire_step` 0x07DCFE).
  The shell's speed comes from the power (`tankspk_player_shot_velocity` 0x07DDA2); no wind term
  was seen in that routine.
- **Hits:** when the shell lands on a vehicle it takes **1, 2 or 4** health, by where it hits and
  by the shooter's crate item; it is halved when the target holds item 4 (at least 0;
  `tankspk_shell_impact` 0x06BF7B). After each shot `tankspk_check_result` (0x07A629) looks for an
  empty bar: the player's → state 3 (lost), the computer's → state 4 (stage clear) or 5 after the
  last stage, with sfx 0x34/0x35/0x36; otherwise the turn passes.
- **Supply crates:** at the start of a turn a crate may drop by rand, at one of two places on the
  field, and falls on its parachute (`tankspk_maybe_drop_crate` 0x06C6C8). The vehicle that drives
  over the landed crate takes its item 1–5 (sfx 0x32; `tankspk_player_take_crate` 0x07DE92,
  `tankspk_com_take_crate` 0x0796DF); the computer drives to it on purpose when it is its target.
  Item 4 halves the damage taken; item 5 repairs **+3** health (at most 12;
  `tankspk_player_use_repair` 0x07DF0B). Item 3 also lets the player's shells pass the tower:
  on the player's turn a shell in the box x 0x1BF–0x1F2, y 0x64–0xD7 is stopped unless the
  player holds item 3 ([0x16DD] = 3) (`tankspk_shell_hits_tower` 0x06BF02) *(code, tenth
  pass)*. What items 1 and 2 do apart from the damage step was not pinned.
- **Effects**: up to 6 smoke and explosion effects run at once (`tankspk_effect_start` 0x06C2D4,
  `tankspk_effects_clear` 0x084143); the two crates are cleared at set-up (0x0841AB) *(code)*.
- **The computer's vehicle** changes with the stage: kind 1–5 with sprites 0x101, 0x125, 0x16D,
  0x191, 0x1B5 for stages 1–5 (`tankspk_com_setup`). Its turn is move, aim (target x and shot
  power by rand), fire (`tankspk_com_turn` 0x07935C).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to move and A to confirm, and describes timing the shot to fire.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the truck, 2 pixels a frame *(observed: it rolled left during Left at frames 660–700; code)* |
| A | start aiming, fix the angle, fix the power and fire *(observed for the first two presses; firing on the second A in the power step from code, `tankspk_player_fire_step` 0x07DCFE)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

STAGE 1 → turns *(observed)*. In code the state [0x1600] runs 0 stage set-up → 1 STAGE banner →
2 play; from play it goes to 3 (lose message, then back to the menu after 110 frames), 4 (stage
clear: next stage, back to 0) or 5 (final message, then back to the menu) *(code, bank 2,
`tankspk_run_state` 0x085F95)*. The stage counter [0x1617] is shown +1 and is only advanced while it
is 3 or less, so stage numbers stop at STAGE 5 *(code, `tankspk_stage_clear` 0x07A274)*; the win
message (state 5) follows when the computer's bar empties in the last stage *(code,
`tankspk_check_result` 0x07A629)*.

## Graphics

*(observed)* A bright sky with clouds over a green hedge, a striped blue-and-white road, yellow
radioactive barrels and crates; chunky vehicle sprites; a grey aiming arc and a glass power tube.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 86–158 sample starts per 300 frames for the whole run, with
no drop-off. Most started waves: 0x12FA07, 0x0E6DAC, 0x150DD1.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).
- Input in play reads Up, Down, Left, Right, A (key code 6) and B (key code 7), each with a
  held-frame counter (0x161E–0x1623) *(code, `tankspk_play_input` 0x083560)*; what B does was not traced.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `tankspk_main` | 0x085F02 | per-frame handler |
| `tankspk_run_state` | 0x085F95 | switch on the state |
| `tankspk_stage_setup` | 0x0840EE | state 0: map, vehicles, objects for the stage |
| `tankspk_stage_banner` | 0x07A114 | state 1 |
| `tankspk_play_input` | 0x083560 | state 2: aiming, power, firing |
| `tankspk_msg_lose_then_exit` | 0x07A1D1 | state 3 |
| `tankspk_stage_clear` | 0x07A274 | state 4 |
| `tankspk_msg_win_then_exit` | 0x07A2EF | state 5 |
| [0x1600] | RAM | state 0–5 |
| [0x1601] | RAM | frame counter |
| [0x1617] | RAM | stage, 0-based (max 4) |
| [0x1618] | RAM | turn (0 player, 1 computer) |
| [0x16D3] / [0x16BA] | RAM | player's / computer's health (12) |
| [0x16DD] / [0x16C0] | RAM | player's / computer's crate item 1–5 |
| `tankspk_player_move` / `tankspk_player_turn` / `tankspk_player_fire_step` | 0x083691 / 0x07DC7E / 0x07DCFE | drive, aim, power and fire |
| `tankspk_com_turn` / `tankspk_com_setup` | 0x07935C / 0x078EC6 | computer's turn; its vehicle by stage |
| `tankspk_shell_impact` / `tankspk_check_result` | 0x06BF7B / 0x07A629 | damage 1/2/4; lost, stage clear or won |
| `tankspk_maybe_drop_crate` / `tankspk_player_take_crate` / `tankspk_player_use_repair` | 0x06C6C8 / 0x07DE92 / 0x07DF0B | supply crates |
| `tankspk_shell_hits_tower` | 0x06BF02 | the tower box stops shells, except the player's with item 3 |
| `tankspk_effect_start` / `tankspk_effects_clear` | 0x06C2D4 / 0x084143 | up to 6 effects |

## Open questions

- What crate items 1 and 2 do apart from the damage step (item 3 also passes the tower *(code)*),
  and how the hit zone is decided.
- Wind: none was seen in the shot velocity routines *(code)*, but the shell flight routine was not
  read in full.
- (Answered: five stages, the win after the fifth *(code)*; crate item 4 halves damage, item 5
  repairs 3.)
