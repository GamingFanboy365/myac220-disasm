# Space Sword

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 265 |
| Program ID | 0x22 |
| Flash bank | 2 |
| Menu path | Mini Game → ACTION, entry 18 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 265` |

A free-flying action game in space: after an intro with a large battleship launching, the player
flies a humanoid mecha armed with a long lance through an asteroid field *(observed)*.

Program 0x22 is shared with 7 other games: Chess, Eat Bean, [Tanks PK](262-tanks-pk.md), Palace Guardian, Nimble Stone, Bombman, [Save The Fallen](267-save-the-fallen.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 265 at 0x08042D calls **`spacesword_main` (0x030000)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 365 at 0x08043B runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- Intro (frames 100–600): a grey battleship slides into view and its engines fire. No input was
  needed to pass it.
- "LEVEL 1". HUD: **SCORE 00000** with a small portrait and a green energy bar at the top left;
  a round green radar at the top right with an arrow in the centre and red blips at the rim.
- The mecha stays at the centre of the screen and the starfield and asteroids scroll past as it
  flies.
- Explosions happened next to the mecha at about frames 1600 and 2100; no enemy was clearly seen
  on screen and the score stayed at 0 in 2 700 frames. The radar blips suggest the enemies were
  off screen *(inferred)*. A later run with `MYAC_WATCH=1625` showed what the explosions were: the
  energy [0x1625] went from 60 to 58, 56, 54, 52 between frames 1 590 and 1 656 and on to 48 by
  frame 2 528, each time written by the homing-missile hit test (pc 0x033C1E) *(observed)*.
- B pressed in play set the guard flag [0x161B] to 1, and releasing it cleared it (frames 1 000 and
  1 102) *(observed)*. Pressed during the LEVEL banner it does nothing, because the play code only
  sees a new press.

### Rules

*(code, bank 2)*

- **Levels.** Each level sends 20, 25, 30 and 30 enemies ([0x160B]) from 12 spawn points, about
  half of each of two types (`spacesword_place_enemies` 0x0322C0). When all are destroyed
  ([0x160E] = 0) the level's boss comes out (`spacesword_update_world` 0x030A66). The bosses
  alternate: one kind on levels 1 and 3 (block 0x16E3; shots and slashes), another on levels 2
  and 4 (block 0x17AB; a pod and a beam). Boss health is 120, 240, 360, 480 by level ([0x19D9]).
  Destroying the level-1/3 boss adds 100 or 500 to [0x1603], the level-2/4 boss 300 or 1000
  (shown × 10)
  (`spacesword_draw_boss1_bar` 0x030D51, `spacesword_draw_boss2_bar` 0x030C79).
- **Score.** [0x1603], drawn with a 0 added (one unit shows as 10 points) (`spacesword_draw_score`
  0x030B17).
- **Weapons.** Three power-up items (0x19E0) set the weapon [0x1618] to their kind: 0 lance,
  1 shots, 2 wave (`spacesword_check_pickups` 0x037CC3, `spacesword_player_hit_check` 0x036E22).
- **Energy.** [0x1625], 60 at the start; the bar shows [0x1626], which falls by 1 toward it each
  frame. An enemy bullet costs 2 (`spacesword_bullets_vs_player` 0x033B07); missiles, boss shots,
  the beam and the pod also hurt. Twelve energy capsules (0x19E9) give +16 each, up to 60. When
  the bar reaches 0 the mecha is destroyed (player state 3): a 42-frame explosion, then the
  destroyed message (state 6) and game over (`spacesword_draw_energy_bar` 0x030BDA,
  `spacesword_draw_explosion` 0x03182A).
- **Guard (B).** While B is held ([0x161B] = 1, sfx 0x41 on the press), hits from the front are
  blocked: `spacesword_guard_blocks` (0x037DEB) lets a hit through only when its direction is
  within 2 of 8 directions of the mecha's facing, i.e. from behind or the side *(code; "front" is
  inferred from the direction test)*.
- **Map and radar.** The play field is 0..0x12C0 in both directions
  (`spacesword_scroll_view` 0x0318C3). The radar shows a blip for each missile, enemy and boss
  within 0x780 of the mecha (`spacesword_draw_radar` 0x030E29).

This title is not in the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf)
(cdn-reichelt.de) used for other Mini Game articles, and no other
description was found.

## Controls

| Button | Action |
|--------|--------|
| D-pad | fly in that direction, with a blue thruster flame *(observed: Up, Right)* |
| A | lance thrust *(observed: A at frame 900, the lance extended at frame 930)* |
| B | guard while held: blocks hits from the front *(code; the guard flag observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Intro (battleship) → LEVEL 1 → play *(observed)*.

In code the state [0x1601] is 7 intro, 0 level set-up, 1 LEVEL banner (90 frames), 2 play, 3 level
clear, 4 all clear, 5 game over, 6 destroyed. When the player's energy [0x1625] runs out, the mecha
explodes (player state 3, 42 frames), then state 6 shows a message for 90 frames and leads to 5
(game over, back to the menu). (Earlier versions of this article had [0x17C2] as the energy: it is
the level-2/4 boss's beam timer, −1 when no beam is out; it stayed −1 through level 1 while the
energy [0x1625] fell *(observed)*.) A level clear advances
the level [0x1602]; after level 4 the all-clear message (state 4) ends the game *(code, bank 2,
`spacesword_level_clear` 0x03030C, `spacesword_draw_explosion` 0x03182A)*: there are **4 levels**.

## Graphics

*(observed)* A deep blue starfield with grey asteroids; a detailed battleship sprite set in the
intro; an orange-and-white mecha with animated thrusters.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Only 32 and 18 sample starts in the first two 300-frame
blocks (the intro), then 85–114 per 300 frames. Most started waves: 0x150DD1, 0x13BBD9,
0x13B8D5.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `spacesword_main` | 0x030000 | per-frame handler |
| `spacesword_intro` | 0x037FB7 | state 7: battleship intro |
| `spacesword_level_setup` | 0x0300C4 | state 0 |
| `spacesword_draw_level_banner` | 0x0309D2 | state 1 |
| `spacesword_play` | 0x0302ED | state 2: player, enemies, HUD |
| `spacesword_draw_explosion` | 0x03182A | player state 3: 42-frame explosion, then state 6 |
| `spacesword_player_input` | 0x030416 | D-pad, A attack, B guard |
| `spacesword_update_world` | 0x030A66 | items, boss, enemies, bullets, missiles; boss when no enemy is left |
| `spacesword_check_player_hits` | 0x033AE9 | bullets, missiles, beam, boss shots and pod against the mecha |
| `spacesword_guard_blocks` | 0x037DEB | the B guard test |
| `spacesword_player_hit_check` | 0x036E22 | the weapon's hits (lance, shots, wave) |
| `spacesword_check_pickups` | 0x037CC3 | power-ups and energy capsules |
| `spacesword_draw_energy_bar` | 0x030BDA | bar; 0 → mecha destroyed |
| `spacesword_draw_boss1_bar` / `spacesword_draw_boss2_bar` | 0x030D51 / 0x030C79 | boss bars and boss points |
| `spacesword_draw_radar` | 0x030E29 | radar blips |
| `spacesword_level_clear` | 0x03030C | state 3, level 4 → state 4 |
| [0x1601] | RAM | state 0–7 |
| [0x1602] | RAM | level, 0-based (4 levels) |
| [0x1603] | RAM | score (shown × 10) |
| [0x160B] / [0x160E] | RAM | enemies still to send / still to destroy |
| [0x160F]–[0x1611] | RAM | redraw flags: score, energy bar, boss bar |
| 0x1618 | RAM | the mecha (15 words): weapon, state, guard [0x161B], facing, position, velocity |
| [0x1625] / [0x1626] | RAM | energy / energy shown by the bar |
| [0x17C2] | RAM | level-2/4 boss beam timer (−1 = no beam); not the energy (earlier reading) |
| [0x19D9] / [0x19DA] | RAM | boss health / shown |
| 0x1A0D–0x1A12 | RAM | intro battleship |
- The handler sits at 0x030000, the start of a 64K-word segment, as does
  [Save The Fallen](267-save-the-fallen.md)'s (0x040000).

## Open questions

- What the enemies look like (none was clearly seen on screen) and what the radar's centre arrow
  points to. (Answered: B is a guard; the radar shows missiles, enemies and bosses within 0x780.)
