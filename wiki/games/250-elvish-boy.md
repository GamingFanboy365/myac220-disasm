# Elvish Boy

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 250 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → ACTION, entry 17 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 250` |

A side-scrolling platform game: a red-haired boy in green runs and jumps across tall chequered
pillars by the sea, shooting at birds *(observed)*.

Program 0x11 is shared with 10 other games: [Rally](041-rally.md), [GT Racing](042-gt-racing.md), Pair Match, [Jumping Mary](044-jumping-mary.md), Brick Blaster, [Gather Eggs](052-gather-eggs.md), Herculean Guy, Forest Adventure, [Japanese Sumo](260-japanese-sumo.md), Paper Planes. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 250 at 0x0C3D90 calls **`elvishboy_main` (0x0CB8C7)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 1: game logic runs every frame.
- The twin case 350 at 0x0C3DA1 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **LIFE 3** with three hearts at the top left and **SCORE 0000** at the top right.
- The ground is a row of tall pink-and-blue chequered pillars with gaps between them, decorated
  with sunflowers and red flowers; a city skyline and the sea lie behind. The view scrolls right
  as the boy advances.
- Dark birds swoop in; a yellow spinning star sits on one pillar; a coin was seen floating.
- A heart was lost at about frame 2200 and LIFE went from 3 to 2 at about frame 2350, after
  which the hearts were full again. In code the hearts are hit points within one life: an enemy
  touch costs a heart and gives a short invulnerability; with no hearts left the boy dies and a
  life is lost; falling into a gap (Y > 0x12C) costs a life at once. No lives left → GAME OVER and
  the menu *(code, bank 1, `elvishboy_player_hit` 0x0A5AB9, `elvishboy_player_dying` 0x0A4A7F,
  `elvishboy_check_fall` 0x0A4E6B)*. The observed life loss after a single heart was probably a
  fall *(inferred)*.
- Items *(code, `elvishboy_pickup_items` 0x0A5927)*: an extra life (up to 8), points (score up to
  9 999), a power-up, and a heart (up to 5).
- The score stayed at 0; no level end was reached.

### Rules

*(code, bank 1)*

- **The B ring traps, it does not kill.** When the ring touches an active enemy it disappears
  with sfx 0x28 and the enemy changes to its trapped picture (state 3)
  (`elvishboy_enemy_check_ring` 0x05F3F1). The trapped animation runs (one frame every 12 ticks)
  and the enemy then becomes active again (`elvishboy_enemy_trapped_tick` 0x05F358). So shooting
  does not score by itself *(inferred: no score write in these routines)*, which fits the score
  staying at 0. While an enemy is trapped the boy can stand on it ([0x19DF],
  `elvishboy_terrain_test` 0x0A4EA8); when it breaks free he falls.
- Only one ring can be out at a time (`elvishboy_fire_ring` 0x0A57E0).
- Enemy kind 2 throws objects (enemy kind 8) (`elvishboy_spawn_enemy_shot` 0x05D2B4).
- **Levels.** There are **4 levels**, made of 55, 65, 39 and 54 terrain segments (table 0xA0FE,
  `elvishboy_terrain_init` 0x0C90D7). The camera stops at map x 0x1E00, and when the boy's map x
  [0x19D7] passes 0x1EDB the level is clear (state 4) (`elvishboy_handle_keys` 0x0C6147).
- **Respawn.** After a lost life the boy comes back with 0xB4 frames of power-up glow and 3
  hearts (`elvishboy_player_respawn` 0x0A4AD9), which explains the full hearts seen after LIFE went
  from 3 to 2.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to jump and B to shoot.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | jump *(observed: the boy was in the air during the A presses)* |
| B | shoot: a small blue ring flies forward *(observed at frames 1600 and 1700)*; it traps the enemy it touches for a while *(code)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*.

## Graphics

*(observed)* Bright blue sky with large white clouds, chequered pillars, a far-off city and
sea; small sprites with dark outlines.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 95–112 sample starts per 300 frames throughout. Wave
0x1C18EF started most often (291 times).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1). The `main` case sets all three commit flags.

### Code map

*(code, bank 1; the six-state level frame shared with Forest Adventure, Magnet Boy, Paper Planes
and Highway Racing)*

| Routine or RAM | Address | Role |
|---|---|---|
| `elvishboy_main` / `elvishboy_init` | 0x0CB8C7 / 0x0CB8FC | per-frame handler / set-up on entry |
| `elvishboy_run_state` | 0x0CB968 | state switch (table 0xA106) |
| `elvishboy_setup_level` / `elvishboy_level_intro` | 0x0C900C / 0x0C30CB | states 0 and 1 |
| `elvishboy_read_keys` / `elvishboy_player_update` | 0x0C6038 / 0x0A46D9 | state 2: keys, move, jump, fall |
| `elvishboy_player_hit` / `elvishboy_player_land` | 0x0A5AB9 / 0x0A4A2D | heart lost; no hearts → dying |
| `elvishboy_player_dying` / `elvishboy_check_fall` | 0x0A4A7F / 0x0A4E6B | life lost; none left → state 3 |
| `elvishboy_pickup_items` | 0x0A5927 | extra life, points, power-up, heart |
| `elvishboy_game_over_exit` / `elvishboy_level_clear` / `elvishboy_all_clear_exit` | 0x0C313E / 0x0C31B9 / 0x0C323D | states 3, 4, 5 |
| `elvishboy_handle_keys` | 0x0C6147 | walk, scroll, next terrain segment, level end; A jump (sfx 0x25), B ring (sfx 0x24) |
| `elvishboy_fire_ring` / `elvishboy_ring_update` | 0x0A57E0 / 0x0C2D38 | the ring shot |
| `elvishboy_enemy_check_ring` / `elvishboy_enemy_trapped_tick` | 0x05F3F1 / 0x05F358 | trap an enemy / free it again |
| `elvishboy_terrain_init` / `elvishboy_load_segment` | 0x0C90D7 / 0x0C9122 | per-level terrain segments |
| `elvishboy_terrain_test` | 0x0A4EA8 | floor under the boy: terrain, platforms, trapped enemies |
| `elvishboy_player_respawn` | 0x0A4AD9 | action 6: glow, 3 hearts |
| [0x1600] / [0x1602] | RAM | state 0–5 / level (4 levels) |
| 0x173C | RAM | 16 enemy records (0x1B words; +0xB state: 2 active, 3 trapped) |
| [0x19DF] | RAM | the enemy the boy stands on |
| 0x19E0–0x19E8 | RAM | ring record |
| [0x19CD] | RAM | player action (5 dying, 6 respawn) |
| [0x19D2] / [0x19D3] / [0x19D4] | RAM | lives (max 8) / hearts (max 5) / score (max 9 999) |
| [0x19D5]–[0x19D8] | RAM | screen X/Y, map X/Y |
| [0x19DD] | RAM | invulnerability count after a hit |

## Open questions

- Whether trapped enemies can be finished off in some other way, and what the power-up glow does.
  (Answered: the ring traps rather than kills, so shooting does not score by itself *(inferred)*;
  4 levels of 55, 65, 39 and 54 terrain segments *(code)*.)
