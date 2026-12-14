# City Battle

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 292 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | Main menu carousel, entry 13 of 19. No settings screen is shown |
| Settings screen | none (slot 392 is not a settings slot) |
| Start the game directly | `myac220emu ROM -c 292` |

A horizontally scrolling shoot-'em-up over a city. Program 0x32 is shared with Ice Hockey and
Curling. The menu name string is not in any Mini Game list; the game is reached only from the
carousel ([docs/game-list.md](../../docs/game-list.md)).

Code entry points *(code, bank 3)*:

- Start-up copies the catalog number to RAM 0x2155 at 0x0B5A30; getter 0x0B7135.
- The dispatcher at 0x0B3AD4 (limit 0x18A, table at CPU 0x800B) sends slot 292 to 0x0B3D44,
  which calls **0x030000** and then the frame wait 0x0AFF98 with argument 2 (logic every second
  frame).

## Gameplay

*(observed)*

- "LEVEL 1" blinks over the city, then the player's ship flies in from the left. It is drawn white
  for a short time and then red with a blue exhaust flame (the white phase is *inferred* to be the
  usual entry blink).
- The background scrolls; tall stone towers pass in front of the skyline.
- Enemies: waves of jets (green, then blue, then red formations) that fire small bullets, a red
  motorbike and a red tank on the road at the bottom.
- Destroyed enemies explode; the score went from 00000 to 00020 after shots hit.
- The energy bar at the top left shrank after the ship was hit, and in a 2 700-frame run the lives
  counter went from ×5 to ×4.
- Power-ups and the use of the bottom bar were not seen in action.

### Rules

*(code, bank 3)*

- **Power bar.** Kills count toward a power capsule (`citybattle_spawn_capsule` 0x036271); when the
  ship touches the capsule, the capsules held [0x160D] go up by 1 with sfx 0x22
  (`citybattle_update_capsule` 0x036364). The five boxes of the bottom bar light up when their cost
  (ROM table 0xC5D5–0xC5D9) is covered by [0x160D], and **B** buys the weapon, subtracting its
  cost, with sfx 0x2F (`citybattle_power_bar` 0x036706). Losing a life clears the capsules
  (`citybattle_reset_player` 0x03127C).
- **Shots.** The player's shots are 22 records of seven kinds (`citybattle_update_shots`
  0x031829); some kinds start explosions of their own. A kill adds to SCORE [0x1609], which is drawn
  with a fixed trailing 0 (`citybattle_shot_hit_test` 0x031E71, `citybattle_draw_score` 0x036AA8).
- **Lives.** When the ship's explosion ends, lives [0x160C] at 0 give state 5 (game over),
  otherwise one life is taken and the ship flies in again with a 90-frame entry (the white blink)
  (`citybattle_update_explosions` 0x035F51, `citybattle_reset_player`).
- **Bosses.** Each of the 4 levels has its own boss routine (`citybattle_update_boss` 0x037087);
  the boss starts with energy 100 (`citybattle_init_boss` 0x037033) and fires its own shot list
  aimed at the ship. A road enemy is copied from a level table every 0x1D frames
  (`citybattle_spawn_ground_enemy` 0x035932).
- **Enemy kinds** *(ninth pass)*. Each enemy kind has its own routine (`citybattle_enemy_kind0`
  0x033732 … `citybattle_enemy_kind9` 0x034AE7). Kinds 0 and 1 only move; kinds 2 and 3 fire
  kind-6 shots; kind 4 aims at the ship and fires a kind-3 shot; kind 5 moves but never fires;
  kind 6 aims and fires two kind-3 shots; kind 7 fires kind-3 shots timed against the ship's
  height (timing inferred); kind 8 is a large enemy firing kind-3 and kind-6 shots; kinds 8 and 9
  die in a chain of explosions.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the ship in all directions: Right moved it right, Up moved it to the top of the screen *(observed)* |
| A | fire *(observed: enemies exploded and the score rose while A was being pressed)* |
| B | buy a lit weapon box of the power bar, paying its cost in capsules *(code, `citybattle_power_bar` 0x036706; which box is bought when several are lit was not read)* |

## Settings screen

None.

## Screens and modes

"LEVEL 1" → play *(observed)*. A boss, level end, game over and continue screens were not reached.

## Graphics

*(observed)*

- Top HUD: an energy bar, a ship icon with **×5**, and **SCORE 00000**.
- Bottom HUD: a bar with five boxes, **MISSILE, LASER, RIPPLE, OPTION, FORCE**, under a yellow and
  black hazard stripe.
- Background: a sky with clouds, a distant skyline and a nearer layer of brown buildings, plus tall
  towers that scroll past in front.

The power-up bar's names resemble the power meter of Konami's *Gradius* series, whose weapons
include Missile, Laser, Option and a Force Field (checked against StrategyWiki's *Gradius III*
weapons page). This is a resemblance of interface wording only; no assets were compared.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 292`, A pressed every 40 frames from
frame 200, with short Left, Right and Up holds) recorded 105 distinct sprite images (2-bpp 8, 4-bpp
97; most common sizes 64×64 (30), 64×32 (22), 64×16 (14)), 1 layer image and no meta-sprites. The
run starts the game directly, so it covers only the screens reached with that input.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Continuous music with effects: about 100 sample starts per
300 frames, most often waves 0x1BFB26, 0x1C47BA, 0x15C5C7, 0x1CBE1A and 0x1AF5A2.

The music loops: with the repro below, 72–111 sample starts in every 300-frame window to frame
2700 (100, 103, 89, 72, 83, 81, 86, 102, 111) *(observed)*. An earlier emulator build stopped the
music at frame 2348, when the song looped (also in Crazy Moto and Racing); that was the emulator,
now fixed ([docs/spu.md](../../docs/spu.md) §7).

Repro: `MYAC_SPU_TRACE=1 myac220emu ROM -c 292 -f 2700 -i C:200:200:204` and count the
`spu start` lines per 300 frames.

## Unused content

None found yet. Not examined beyond the first part of level 1.

## Notes for ports

- Logic every second frame (wait argument 2).
- No settings hand-over: the game uses its own defaults.

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `citybattle_main` / `citybattle_init` | 0x030000 / 0x030094 | per-frame handler / set-up on entry |
| `citybattle_load_level` | 0x03010B | state 0: palettes, 0x200 × 0xD0 map |
| `citybattle_level_intro` | 0x030629 | state 1: LEVEL banner |
| `citybattle_enemy_kind0` … `citybattle_enemy_kind9` | 0x033732 … 0x034AE7 | one routine per enemy kind; kind 5 never fires, 8 and 9 end in chain explosions |
| `citybattle_state_play` | 0x0306B2 | state 2: per-frame play |
| `citybattle_state_level_clear` | 0x030834 | state 3: next level; after level 4 → state 4 |
| `citybattle_state_game_complete` | 0x030F83 | state 4: final banner → menu |
| `citybattle_state_pre_game_over` / `citybattle_state_game_over` | 0x030FF1 / 0x031030 | states 6 and 5: game over → menu |
| [0x1607] / [0x1608] | RAM | state 0–6 / level (4 levels) |
| `citybattle_handle_input` / `citybattle_fire` | 0x0308B5 / 0x0316D3 | D-pad moves, A fires the current weapon |
| `citybattle_update_player` | 0x0312DF | ship record 0x1612; leaving at the end of a level gives state 3 |
| `citybattle_power_bar` | 0x036706 | the bottom bar; B buys |
| `citybattle_update_explosions` | 0x035F51 | lives, game over (state 5) |
| `citybattle_update_boss` | 0x037087 | the four boss routines (0x0370BF, 0x03790A, 0x038131, 0x03885D) |
| [0x1609] / [0x160C] / [0x160D] | RAM | SCORE / lives / power capsules held |

## Open questions

- Which weapon each box gives, and which box B buys when several are lit. (Answered: capsules
  from kills fill the bar and B buys.)
- Boss behaviour and continue rules. (There are **4 levels**, then a final banner and the menu;
  game over also returns to the menu, with no continue state in the code *(code,
  `citybattle_state_level_clear` 0x030834)*.)
