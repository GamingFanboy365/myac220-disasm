# Seize Jewelry

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 222 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → ACTION, entry 12 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 222` |

A climbing game on sloping stone ramps joined by wooden ladders: round brown-and-orange objects
roll down the ramps while the hero climbs towards a pirate and a treasure chest at the top
*(observed)*. The rolling objects are called boulders below, as in the code names; the pirate has
a stack of barrels beside him, so they are probably barrels *(inferred)*.

Program 0x41 is shared with 16 other games: Cake Party, Cartoon Puzzle, Good Fisherman, Jumping Eggs, [Motocross](220-motocross.md), Open Gold Box, Super Brick, X Training, Super Porter, Gas Station, Super Pizza, [Dodgeball](228-dodgeball.md), [Greedy Girl](229-greedy-girl.md), Panda Labyrinth, [Beach Volleyball](231-beach-volleyball.md), Cake Store. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 222 at 0x08E3E1 calls **`seizejewelry_main` (0x043800)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 322 at 0x08E3EF runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **BONUS 3000** with a blue diamond icon at the top left, **SCORE 00000** at the top right,
  a lives counter with the hero's red-haired head at the bottom left (starting at **8**), and
  **L=01** (level) at the bottom right.
- Three or four sloping ramps of grey stone with grass and pebbles at the bottom, connected by
  ladders; a stone ledge at the top. Boulders appear at the top and roll down the slopes, falling
  from ramp to ramp.
- The bonus counts down by 100 about every 100 frames (3000 at frame 200, 2300 at frame 1000)
  and goes back to 3000 after a life is lost. *(code)* BONUS is [0x1607] drawn with "00" after
  it; it falls by one once every 60 game frames of play (120 video frames, which fits the
  observed rate), and **at 0 the hero dies** (action 5) (`seizejewelry_update_bonus` 0x044021).
  So the bonus is also the time limit for a life.
- A boulder hit costs a life: 8 → 7 at about frame 1050, 7 → 6 at about frame 1900.
- The top was not reached in play. *(Eleventh pass, observed with the scroll [0x1605] poked to
  0x17 from frame 200.)* The villain at the top is a **pirate** (hat with a skull, eye patch) with
  a stack of barrels beside him, in front of a stone archway; a closed **treasure chest** stands on
  the ledge to his right, with a ladder down from it.
- **The goal is the chest.** When the hero climbs onto the top ramp (ramp 0) by a ladder,
  `seizejewelry_hero_ladder` sets [0x1765] = 1 and the goal action 6 starts; the chest then opens
  and shows its gold, frames 1–6 every 4 ticks (`seizejewelry_draw_chest_open` 0x046E1D)
  *(code; observed with [0x1765] poked to 1 at frame 300: the chest open and full of gold)*.

### Rules *(code, bank 4, seventh pass)*

- **Boulders.** The villain at the top throws boulders (up to 20 at once) that drop to the next
  ramp and roll along it; past a ramp's end they fall to the next ramp, and past the last ramp
  they are freed. Speed is one of three values at random on levels 1–3, then the slowest or fastest
  50/50 (`seizejewelry_spawn_boulder` 0x044247). Every other boulder (the odd-numbered records)
  goes **down a ladder** it reaches, unless the hero holds the smash item
  (`seizejewelry_boulder_roll_right` 0x044533, `seizejewelry_boulder_at_ladder` 0x0464AC).
- **Pick-ups** (`seizejewelry_check_pickups` 0x046520). Three lists:
  - score items, worth **5, 10 or 20** points with a pop-up (`seizejewelry_popup_points`
    0x045DB4, sfx 0x0A);
  - a **smash** item: afterwards the hero breaks boulders he walks into (sfx 0x28)
    (`seizejewelry_check_boulder_hits` 0x046973);
  - a **power-up**: the hero changes sprite and survives one boulder hit, losing the power-up
    instead (`seizejewelry_hero_power_up` 0x045511, `seizejewelry_hero_power_lost` 0x04566F).
- **Boulder hits.** A boulder touching the hero kills him (sfx 0x25) unless one of the items
  above saves him; a falling boulder always hits (0x046973).
- At the level start the hero blinks for 0x19 ticks (`seizejewelry_hero_start` 0x045836).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to move and A to jump, and describes dodging the rolling stones thrown
by a villain at the top while climbing to the top level.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk along a ramp *(observed)* |
| Up / Down | climb a ladder *(code, `seizejewelry_hero_ladder` 0x0450E8)* |
| A | jump: in place when standing, or 0x11 px a frame forward when walking, over three animation frames (one every 3 ticks), landing back on the ramp (`seizejewelry_hero_jump` 0x0458B4, actions 0x0B / 0x0C) *(code; observed: A at frame 200 set the action [0x1611] to 0x0B, back to 0 at frame 221)*; matches the Denver overview |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. No level clear or game over was reached in play. In code a level
banner (state 1) comes before play; a hit costs a life and resets the level's objects; with no
lives left a GAME OVER banner leads back to the menu; a cleared level leads to the next, and a
final banner follows the last *(code, bank 4, `seizejewelry_lose_life` 0x0453D3)*.

## Graphics

*(observed)* A bright blue sky with clouds and a waterfall, stone-block ramps with grassy edges,
light wooden ladders, brown-and-orange rolling boulders.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 94–121 sample starts per 300 frames to frame 2100, then 58
and 4. Most started waves: 0x16F781, 0x1914CF, 0x16FA85.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).
- The bonus value restarts with each life.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `seizejewelry_main` / `seizejewelry_init` | 0x043800 / 0x043856 | per-frame handler / set-up on entry (music 7) |
| `seizejewelry_load_level` | 0x0438D1 | state 0: background, level objects |
| `seizejewelry_state_intro` | 0x043942 | state 1: level banner (0x043DA0) |
| `seizejewelry_state_play` | 0x04394E | state 2: play-field updates |
| `seizejewelry_lose_life` | 0x0453D3 | hit: lives − 1 and level objects reset; none left → state 6 |
| `seizejewelry_state_level_clear` / `_game_complete` | 0x04396F / 0x043BCE | states 3 and 4 |
| `seizejewelry_state_out_of_lives` / `_game_over` | 0x043C4C / 0x043CC3 | states 6 and 5 → menu |
| `seizejewelry_handle_input` | 0x043A02 | Left/Right, Up/Down (ladders), A → hero action |
| `seizejewelry_update_hero` | 0x044AF4 | switch on the hero's action (0–0x0C) |
| `seizejewelry_check_footing` | 0x045ADD | past the end of a ramp → fall |
| `seizejewelry_hero_goal` | 0x0454A3 | action 6: goal animation, then state 3 |
| `seizejewelry_draw_chest_open` | 0x046E1D | the chest opening (frames 1–6) once [0x1765] = 1 |
| `seizejewelry_hero_jump` / `seizejewelry_hero_jump_b` | 0x0458B4 / 0x045AD1 | A: the jump (actions 0x0B / 0x0C) |
| `seizejewelry_update_bonus` | 0x044021 | BONUS − 1 every 60 frames; 0 → the hero dies |
| `seizejewelry_draw_hud` | 0x043EAB | score, lives, level, bonus |
| `seizejewelry_spawn_boulder` / `seizejewelry_update_boulders` | 0x044247 / 0x044382 | boulders (states 0–4, table 0x9A7D) |
| `seizejewelry_boulder_roll_right` / `_roll_left` / `_fall` | 0x044533 / 0x044685 / 0x0447D6 | rolling, ladders, falling |
| `seizejewelry_update_villain` / `seizejewelry_villain_throw` | 0x045E12 / 0x045F0D | the villain throws boulders |
| `seizejewelry_check_pickups` / `seizejewelry_collect_item` | 0x046520 / 0x045BD8 | the three item lists / score items |
| `seizejewelry_popup_points` | 0x045DB4 | 5 / 10 / 20 points |
| `seizejewelry_hero_power_up` / `seizejewelry_hero_power_lost` | 0x045511 / 0x04566F | survive one hit |
| `seizejewelry_check_boulder_hits` | 0x046973 | boulder against hero: break, lose the power-up, or die |
| 0x161E | RAM | 20 boulder records of 8 words |
| [0x1601] / [0x1600] | RAM | state / frames in the state |
| [0x1603] / [0x1607] | RAM | SCORE / BONUS ÷ 100 |
| 0x160E / [0x1611] | RAM | hero record / its action (0 stand, 1/2 walk, 3 fall, 4 ladder, 5 dying, 6 goal, 0x0B / 0x0C jump) |
| [0x1605] / [0x1765] | RAM | vertical scroll (0x17 shows the top) / 1 = the goal reached, chest opening |
| [0x1602] / [0x1606] | RAM | level / lives |

## Open questions

- Is the remaining bonus added to the score at the top? Are there points for jumping boulders?
  (Points come from score items worth 5/10/20 *(code)*.)
  (Answered: the bonus running out kills the hero *(code)*.)
