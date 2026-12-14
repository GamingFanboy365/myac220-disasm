# Jack Adventure

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 97 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → ACTION, entry 11 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 97` |

A side-view platform game on the polar sea: a boy in a red hood starts on an ice cliff and has
to cross water where a whale swims and ice floes drift *(observed)*.

Program 0x13 is shared with 13 other games: [Crossing](084-crossing.md), [Table Football](085-table-football.md), [Archery](086-archery.md), Color Bead Loops, [Soda Pop](088-soda-pop.md), Shape Switcher, [Crazy Push](091-crazy-push.md), Maze Of Doors, Spin Match, [Climbing Expert](094-climbing-expert.md), [Follow Me](095-follow-me.md), On Fire, Magnet Boy. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 97 at 0x0C3D4B calls **`jackadventure_main` (0x062FC9)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 197 at 0x0C3D59 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **LIFE 03** at the top left, **SCORE 0000** at the top right, **LEVEL 1** at the bottom
  left.
- The scene: a snow-capped ice cliff at the left, a starry night sky, snowy mountains behind, and
  turquoise water with a large spotted whale that spouts a green jet from its blowhole, plus a
  few ice floes to the right.
- Walking off the cliff into the water costs a life (03 → 02 at about frame 1000, then a fade
  and a restart on the cliff; 02 → 01 at about frame 2300).
- The score stayed at 0 and the far side of the water was not reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to move, Up to jump, Down to go down and A to shoot, and describes the
aim as escaping from a strange place.

### Rules

*(code, bank 1, sixth pass)* The game is built on the same template as
[Herculean Guy](098-herculean-guy.md).

- **Moving.** Left/Right walk; **A jumps** (y speed −10) when the boy stands on something; Down
  crouches; gravity adds 1 a frame up to 9. Up is not read (`jackadventure_player_control`
  0x0620CF). The boy is kept 20 pixels from each end of the level, and the camera follows him.
- **Water.** Falling below the water line (y above 0xCF) costs a life with sfx 0x8D
  (`jackadventure_player_in_water` 0x061DCD, `jackadventure_player_anim_update` 0x06083D), as seen.
  Dangerous objects knock the boy back (hit action, sfx 0x18).
- **Objects** come from per-screen-column lists in flash and are spawned near the camera, up to 16
  at a time; kinds include platforms the boy can land on, walkers that patrol between two limits,
  and objects that change shape on a timer (`jackadventure_objects_spawn` 0x060DC8,
  `jackadventure_objects_update` 0x06273E).
  *(Tenth pass, code.)* Objects are spawned as their screen column comes into view and dropped
  when they scroll out, but objects of class 1 with kind 0 or 7 keep their spawned flag when
  dropped, so they never come back (`jackadventure_object_no_respawn` 0x060CBF, used by
  `jackadventure_objects_despawn` 0x060CEC). Solid contacts are tested only for class 0 and for
  class 1 kinds 2, 3, 4, 5, 8 and 9 (`jackadventure_object_is_solid` 0x061226).
- **Score.** Pick-ups give **100** (sfx 0x2C); the goal object gives **1000** and ends the level
  once the boy stands still (`jackadventure_player_collisions` 0x061EF8). Score 0–9999.
- **Levels and lives.** **4 levels**; after the fourth the all-clear event ends the game. Lives are
  kept within 0–9 (3 at the start, as seen); at 0 the game-over event ends it
  (`jackadventure_add_lives` 0x06062D, `jackadventure_event_update` 0x062CCB). The background
  alternates between two looks by level (`jackadventure_level_bg` 0x0603A5 returns 1 for even
  levels).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | jump *(observed: A at frame 400 made the boy jump; Up at frame 300 did nothing)* |
| Up | no visible effect *(observed)*; not read by the game *(code, 0x0620CF)* |
| Down | crouch *(code)* |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

The emulator shows A as jump on this unit, not Up as in the Denver overview; the code agrees.
There is no shooting: the control routine has no shot *(code)*.

## Screens and modes

Play starts at once; a fade to black after a life is lost *(observed)*. In code the event
[0x160A] freezes play while it runs: 1 level start (banner), 2 level clear, 3 all clear, 4 life
lost (the level restarts), 5 game over; 3 and 5 leave the game.

## Graphics

*(observed)* Night-time arctic scene in blues and whites with a large whale sprite and a water
spout animation; the hero is a small sprite with a red hood.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 69–82 sample starts per 300 frames throughout. Most started
waves: 0x1E0DB5, 0x1BAE31, 0x1E0A4F.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 1)* `jackadventure_main` (0x062FC9) is the per-frame handler; `jackadventure_init`
(0x062F54) runs on entry (music 0x21); `jackadventure_screen_transitions` (0x062ED7) handles
screen states 0–3; `jackadventure_read_keys` (0x0606A9) reads A, B and the D-pad into 0x160C only
while no event is running ([0x160A] = 0, set by `jackadventure_set_event` 0x06059F) and the test
0x060669 ([0x1669] = 7..9) fails; the event test is `jackadventure_input_allowed` (0x060696), which
five game routines also use.

| Routine or RAM | Address | Role |
|---|---|---|
| `jackadventure_level_setup` | 0x0605B9 | level header, background, scroll, player, objects |
| `jackadventure_player_control` | 0x0620CF | walk, A jump, Down crouch, gravity |
| `jackadventure_move_with_collision` | 0x061482 | pixel steps against platforms and solid objects |
| `jackadventure_player_collisions` | 0x061EF8 | goal, water, hazards, pick-ups |
| `jackadventure_player_in_water` | 0x061DCD | y above 0xCF |
| `jackadventure_objects_spawn` / `_despawn` / `_update` | 0x060DC8 / 0x060CEC / 0x06273E | objects by screen column; kinds 0–14 |
| `jackadventure_camera_follow` / `jackadventure_scroll_background` | 0x060ADD / 0x062DFD | camera; background at half speed |
| `jackadventure_add_score` / `_add_lives` / `_add_level` | 0x0605E9 / 0x06062D / 0x06060C | 0–9999 / 0–9 / 0–3 |
| `jackadventure_event_update` | 0x062CCB | events 1–5 |
| `jackadventure_draw_lives` / `_draw_score` / `_draw_level` | 0x0629CA / 0x062AB1 / 0x062BD6 | LIFE, SCORE, LEVEL |
| [0x1604] / [0x1605] / [0x1606] | RAM | level 0–3 / lives / score |
| [0x160A] | RAM | event |
| 0x1663 | RAM | player record (+6 action, +0xE in the air) |

## Open questions

- Is the whale a moving platform (its back) or a hazard? Is the spout a lift?
- Which object kinds are the whale and the floes?
- (Answered: pick-ups score 100 and the goal 1000 *(code)*.)
