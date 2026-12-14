# Crazy Tank (CRAZYTANK)

Markers used below: *(observed)* = seen in `myac220emu`; *(code)* = read from the code or RAM,
with addresses; *(inferred)* = a conclusion not checked directly.

## Overview

| | |
|---|---|
| Catalog number | 290 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | none: hidden. No list or carousel entry uses slot 290 (see [the menu's unused content](../menu/unused-content.md#five-hidden-games)) |
| Start it | `myac220emu ROM -c 290` |

A top-down tank game where the player defends a base. It plays much like Namco's Battle City
(Famicom, 1985), which was checked with a web search. Nothing in the ROM names that game.
Program 0x32 also runs Ice Hockey, Curling, City Battle, Jumping Ball, Mad Ball, Glide Object,
Tower Defense and Submarine ([docs/game-list.md](../../docs/game-list.md)).

## Gameplay

*(observed)* The whole map fits on one screen. It is a city block with roads, ponds, wooden
crates, striped barriers, flower beds and TNT barrels. A pink base building sits at bottom centre,
and the player's tank starts beside it. Grey enemy tanks drive in from the top and fire. Shooting
an enemy scores 10 points.

- **Life** starts at 10 and drops by one each time the player's tank is hit (10 → 9 → 8 seen;
  about 3 near the end of another run). In code Life is the number of **tanks (lives)**: a new tank
  has armour 1, so one hit destroys it and costs a Life; a new tank then spawns at the start point
  (`crazytank_check_destroyed` 0x0A97F1, `crazytank_spawn_player` 0x0B07B4) *(code, bank 3)*.
- **The base:** when it is destroyed, a large explosion fills its place, "Game Over" is shown,
  and the game returns to the main menu. This happened in both long runs, with Life still above
  zero:
  - random input: base destroyed at about frame 3390, menu at frame 3584;
  - scripted run that mostly faced up and fired: menu at frame 4976 (`bank 3 -> 0` in the log).
- In the first run the player's tank was next to the base and facing it when it blew up. The
  player's own shell may have destroyed it, as the playtest suspected; the code confirms that own
  fire hurts the base: a shell that hits the base takes its power off the base's 9 hit points
  whoever fired it (`crazytank_shell_hit_map` 0x07AFC1) *(code)*.
- *(code)* Each level sends **21 enemy tanks**, at most 3 at once, from three entry points; the
  level is cleared when all 21 have been sent and none is left. Enemies score 10, 20, 30 or 40 by
  kind. There are **12 levels**, then an all-clear screen and the menu. Items lie on the map:
  Life + 1, an armour/gun upgrade (up to 4), more speed, a base wall, and a shield.

A level was never cleared, and Life was never run down to zero in play. In code a destroyed tank
with Life 0 ends the game (`crazytank_spawn_player` 0x0B07B4). No crash, freeze or graphics fault
was seen in about 8600 frames of play.

*(code, bank 3, tenth pass)*

- **Enemy movement**: at each cell an enemy weighs its four directions by the level; the chance
  of turning grows with the level (2 × level + 0x0A, plus 0x32 for a reverse)
  (`crazytank_enemy_choose_direction` 0x089DFC, `crazytank_enemy_follow_hints` 0x08A3AB).
- **Base-wall item**: swaps the cells round the base for a stronger tile (2 hit points; the tile
  kind changes above levels 3, 6 and 9) and puts the old cells back when it runs out
  (`crazytank_fortify_base` 0x09F7A9, `crazytank_restore_base_wall` 0x09FF0C).
- **Level graphics**: sprite set 0x7C on levels 1–6, 0x4A on 7–9 and 0x4C on 10–12
  (`crazytank_draw_level_pieces` 0x0A805C). Shells come in kinds 1–4, drawn by kind
  (`crazytank_draw_shells` 0x07CBF6; that the kind is the gun level is *inferred*).

## Controls

*(observed)*

| Button | Action |
|--------|--------|
| D-pad | turn and drive in four directions |
| A | fire |
| B | no visible effect; the key routine reads only the D-pad and A *(code, `crazytank_read_keys` 0x0B16A2)* |
| Back key (port C bit 11) | pause box with resume / exit; exit returns to the main menu |

## Screens and modes

*(observed)* One play screen, the pause box, and the "Game Over" ending. No title screen, level
intro or level-clear screen was seen. The code has a sliding overlay with a level banner, level
clear, all clear and game over (`crazytank_result_screen` 0x0A845F) *(code)*.

## Graphics

*(observed)*

- Bright green tiled grass, grey roads with zebra crossings, blue ponds with stone rims, wooden
  crates, yellow-and-black striped blocks, flower beds, and barrels marked "TNT".
- The base is a pink, crystal-like building.
- HUD bar along the bottom: "Level", "Score" and "Life" in rainbow-gradient lettering. The numbers
  look like seven-segment LCD digits, with unlit segments drawn as dim "8"s. For example, Level
  reads as a dim 8 followed by a lit 1, and Score as dim 8s followed by a lit 20. This looks
  deliberate (an LCD style) and is not corruption *(inferred)*.

## Sound

Sound plays through the runs *(observed: the recorded audio is never silent)*, so there is probably
background music *(inferred)*. Not identified.

## Unused content

None found inside the game. B did nothing visible here *(observed)*; the code does not read it
*(code)*.

## Notes for ports

- Losing the base ends the game no matter how much Life is left *(observed twice)*.
- The HUD digit style (dim "8" segments behind lit ones) is part of the graphics, so a port should
  draw it, not treat it as a glitch.

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `crazytank_main` / `crazytank_init` | 0x0B0F67 / 0x0B0FD2 | per-frame handler / set-up on entry |
| `crazytank_start_level` / `crazytank_setup_level` | 0x0B1042 / 0x0B1052 | Life 10 on level 1, base 9, 21 enemies, map, items |
| `crazytank_update` | 0x0B1579 | per frame: input, enemies, player, shells, hits, level end, drawing |
| `crazytank_read_keys` / `crazytank_player_fire` | 0x0B16A2 / 0x07A19A | D-pad and A only |
| `crazytank_enemy_spawner` / `crazytank_add_enemy` | 0x088EF3 / 0x088F8C | up to 3 at once, 21 per level |
| `crazytank_shell_hit_map` | 0x07AFC1 | walls and the base lose hit points (any owner) |
| `crazytank_shell_hit_tank` / `crazytank_check_destroyed` | 0x07B210 / 0x0A97F1 | armour, Life − 1, enemy score |
| `crazytank_spawn_player` | 0x0B07B4 | new tank, or game over at Life 0 |
| `crazytank_item_pickup` / `crazytank_place_items` | 0x0B09A9 / 0x0B3DAE | five item kinds |
| `crazytank_draw_base` | 0x0A8372 | base damage frames; 0 → game over |
| `crazytank_check_level_end` / `crazytank_result_screen` | 0x0A9960 / 0x0A845F | clear, all clear after 12, game over |
| [0x1603] / [0x1605] / [0x1755] | RAM | level 1–12 / score / Life |
| [0x173B] | RAM | base hit points (9) |
| [0x1763] / [0x174D] | RAM | player armour / player state |
| [0x1612] / [0x1616] / [0x1614] | RAM | enemies sent / per level (21) / alive |
| [0x1620] / [0x160E] | RAM | 1 level clear, −1 game over / overlay kind |
| `crazytank_enemy_choose_direction` / `crazytank_enemy_follow_hints` | 0x089DFC / 0x08A3AB | enemy turns, more often at higher levels |
| `crazytank_fortify_base` / `crazytank_restore_base_wall` | 0x09F7A9 / 0x09FF0C | base-wall item on / off |
| `crazytank_draw_level_pieces` / `crazytank_draw_shells` | 0x0A805C / 0x07CBF6 | sprite set by level / shells by kind |

## Open questions

- What do the TNT barrels do when shot? (Level end, own fire on the base and Life 0 are settled
  above *(code)*.)
