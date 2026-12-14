# Balloon Shooting (BALLOON SHOOTING)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 36 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 4 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 36` |

A shooting gallery by the sea: balloons drift across the sky and a boy behind a fence fires pellets
up at them *(observed)*.

Program 0x21 is shared with 13 other games: [Homeward Journey](031-homeward-journey.md), [Bubble Destroyer](032-bubble-destroyer.md), [Hare Fighter](033-hare-fighter.md), [Parking Lot](046-parking-lot.md), [Dogs](047-dogs.md), [Maze Combination](048-maze-combination.md), [Precipice](049-precipice.md), [Monkeys](051-monkeys.md), [Minibee](053-minibee.md), [Rolling Box](054-rolling-box.md), [Cartoon Match](055-cartoon-match.md), [Pool Party](243-pool-party.md), [Pirate Landing](255-pirate-landing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 36 at 0x0801DF calls **`balloonshooting_main` (0x05D4F7)**, then `menu_draw_battery`, sets
  0x1FEF and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 1: game logic runs every frame (60 times a second).
- The twin case 136 at 0x0801F0 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: five red hearts (top left), **LEVEL 1** (top right), a counter **0/300** (bottom right).
- Green balloons and yellow balloons with pink stars float in from the sides. A fires a small red pellet
  upward from the boy. After one balloon burst the counter read **10/300**, so it counts points toward a
  level target of 300 *(inferred)*.
- Other falling objects were seen: an alarm clock and a red gift box.
- One heart turned blue during the scripted run (about frame 900); what took it was not seen
  *(observed)*. The hearts show the health [0x166E] at two points per heart (10 at the start), so a
  blue heart may be a half-lost one *(inferred)*; health 0 or less gives the game-over message
  (sound 0x18) *(code, bank 2, `balloonshooting_draw_hud` 0x073222,
  `balloonshooting_check_game_over` 0x05C879)*.
- *(code, seventh pass)* **What costs health:** a balloon that escapes off the top costs 1 point,
  half a heart (`balloonshooting_move_objects` 0x05C0BF), which fits the half-blue heart seen in play.
  Touching a harmful item costs 4 (two hearts) and starts 60 frames of blinking
  (`balloonshooting_object_effect` 0x05CA6C).
- *(code, seventh pass)* **Scores:** a balloon gives 10 or 20 points at random, not by colour; a
  bonus item 30 or 40 (`balloonshooting_pop_object` 0x05CD39). **Targets** for levels 1–8: 300, 300,
  300, 400, 400, 400, 500, 500 (`balloonshooting_check_target` 0x05CCD4, table 0x9129).
- *(code, seventh pass)* **Items** (`balloonshooting_init_item` 0x080F97): a weapon item (sprite 0x75,
  25 %, not offered once the weapon is at its top level) raises the weapon from one shot to three
  in a column, then three fanned out (`balloonshooting_fire` 0x05D148); a freeze item (sprite 0x76,
  25 %) stops all balloons for 192 frames (`balloonshooting_freeze_balloons` 0x05C991,
  `balloonshooting_update_freeze` 0x05CA4F), probably the alarm clock *(inferred)*; the rest are
  harmful or bonus items, with the harmful share growing with the level. Only one volley of shots
  can be in the air at a time (`balloonshooting_no_shots_live` 0x05D11C).
- *(code, seventh pass)* **Spawning:** a new balloon every 240 frames while at most 2 objects are
  live; an item every 420 or 480 frames (`balloonshooting_spawn_timers` 0x080D59).
- **8 levels**: after the eighth level clear (level [0x166C] > 7) a final message ends the game
  *(code, `balloonshooting_msg_clear_wait` 0x073668)*. Backgrounds and palettes cycle through four
  sets (level mod 4).
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) says the same: shoot the balloons coming from both sides; enough must burst to go on.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | shoot *(observed)* |
| B, Up, Down | no effect seen *(observed)*; B's handler does nothing *(code, 0x05D43D)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

Play starts at once *(observed)*. Level end and game over were not reached in play. In code the
state [0x165A] is 0 level set-up, 1 play, 2 messages; the message sub-state [0x165B] runs start
(0/1), level clear (2/3), game over (4/5) and final (6/7) *(code, `balloonshooting_message_state`
0x073755)*.

## Graphics

*(observed)* Beach town: palm trees, a stone tiki head, a city skyline across the water, white fence along the bottom.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 36 -f 2400`, no input)* Sample starts per 300 frames: 40, 53, 48, 48, 47, 46, 50, 77;
8 distinct waves; most started: 0x150DD1, 0x136037, 0x12D4F1. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1) *(code)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `balloonshooting_main` | 0x05D4F7 | per-frame handler |
| `balloonshooting_read_settings_block` | 0x05BD04 | hand-off block (0x3E7, 0x378) → 0x1661, 0x1670–0x1672, else defaults |
| `balloonshooting_level_reset` / `balloonshooting_level_setup_screen` | 0x05C5F5 / 0x05C6DC | state 0 |
| `balloonshooting_read_input` | 0x05D447 | Left/Right walk, A shoots |
| `balloonshooting_check_game_over` | 0x05C879 | health ≤ 0 |
| `balloonshooting_level_clear` | 0x05C85D | level up, clear message |
| `balloonshooting_message_state` | 0x073755 | state 2 messages |
| [0x165A] / [0x165B] | RAM | state / message sub-state |
| [0x166C] | RAM | level, 0-based (8 levels) |
| [0x166E] | RAM | health, 2 per heart |
| [0x166F] | RAM | score (counter toward the target) |
| 0x16B2 | RAM | 10 objects, 0x24 words each (kind 0 balloon, 1 weapon, 2 freeze, 3 harmful, 4 bonus) |
| `balloonshooting_pop_object` / `balloonshooting_object_effect` | 0x05CD39 / 0x05CA6C | shot or touched objects: points and effects |
| `balloonshooting_move_objects` | 0x05C0BF | an escaped balloon costs half a heart |
| `balloonshooting_check_target` | 0x05CCD4 | level target 300–500 |
| `balloonshooting_fire` / `balloonshooting_no_shots_live` | 0x05D148 / 0x05D11C | weapon levels; one volley at a time |
| `balloonshooting_freeze_balloons` / `balloonshooting_update_freeze` | 0x05C991 / 0x05CA4F | freeze 192 frames |
| `balloonshooting_spawn_timers` / `balloonshooting_init_item` | 0x080D59 / 0x080F97 | spawn timing / item choice |

## Open questions

- Which sprite is which item (the clock is probably the freeze item, the gift box a bonus or
  harmful item *(inferred)*). (Answered: escaped balloons and harmful items cost health; balloons
  give 10 or 20 at random *(code)*.)
