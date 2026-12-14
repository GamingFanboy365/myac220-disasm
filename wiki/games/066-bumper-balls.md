# Bumper Balls (BUMPER BALLS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 66 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → TABLE, entry 10 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 66` |

A flicking game on an octagonal table: the player (pink balls, "human") and the computer (blue balls,
"cpu") each line up their balls on one side and knock the other side's balls off the table *(observed)*.

Program 0x12 is shared with 14 other games: [Robot War](056-robot-war.md), [30 Degree](057-30-degree.md), [Cups Changing](058-cups-changing.md), [PaoPao](059-paopao.md), [West Cowboy](061-west-cowboy.md), [Big Shot Checker](064-big-shot-checker.md), [Happy Night](065-happy-night.md), [Sea Fight](067-sea-fight.md), [Highway Racing](068-highway-racing.md), [Track Racing](069-track-racing.md), [Pocket Change](080-pocket-change.md), [Polar Slot Machine](081-polar-slot-machine.md), [Brain Challenge](082-brain-challenge.md), [Mini Soccer](083-mini-soccer.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 66 at 0x0C3B8D calls **`bumperballs_main` (0x0C7154)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 166 at 0x0C3B9B runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "STAGE 1", "ROUND 1". HUD at the right: a sun badge with the stage number and **ROUND 1**, a **CPU**
  card and a **HUMAN** card, each with three stars.
- A row of blue balls stands along the top of the table and a row of pink balls along the bottom.
- A white hand pointer moves with the D-pad. With it on a pink ball, A selects the ball: a bracket
  appears with a dotted aim line. Holding A fills a power bar under the ball; on
  release the ball shoots along the aim line. One shot knocked two blue balls off the top of the table.
- The aim line does not move by itself: with no input it stayed straight up from frame 561 to 750,
  and Left then turned it ([0x1638] 0x10E down to 0xA2 by frame 789) *(observed)*. An earlier note
  here said the line swings back and forth; that was wrong.
- The computer shoots as soon as the player's balls stop: after a shot released at frame 640, the
  turn word [0x1608] went from 2 back to 1 at frame 751, when a blue ball rolled down the table, and
  the pointer was back by frame 850 *(observed)*.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A held to get ready, released to hit; the aim is to knock all
  the other side's balls out.

### Rules *(code, bank 1, eighth pass)*

- Each side has its own balls: records 0–4 are the player's and 5–10 the computer's
  (`bumperballs_pick_random_ball` 0x07AAEF).
- **Pointer.** The D-pad moves the hand 1 to 5 pixels a step, faster the longer it is held, and keeps
  it inside the table outline (`bumperballs_move_pointer` 0x07892C; observed: Down held from frame
  500 moved [0x1648] by 1, 1, 1, 2 … 5 pixels a step until it stopped at the edge). A on a ball (within 11
  pixels, `bumperballs_ball_at_point` 0x078BE7) selects it (sfx 0x4D).
- **Aim.** Left / Right turn the aim by 2, 4, 6, 8 then 10 degrees a step as they are held longer
  (sfx 0x4C); it starts at 270° (straight up) (`bumperballs_turn_aim` 0x078CE7,
  `bumperballs_reset_round` 0x0782B5). A goes on to the power bar.
- **Power.** With A held the bar starts after 4 steps and runs 1 to 10 and back; releasing A shoots
  with speed (power + 2) × 64 along the aim; releasing too early goes back to aiming
  (`bumperballs_power_input` 0x078F05, `bumperballs_shoot_ball` 0x078F84; observed: power [0x1634]
  1 → 7 from frame 609 to 639).
- **Computer.** It picks one of its balls, aims at a target point or at the nearest ball, shoots
  with power 5 + a random 0–9 and hands the turn back (`bumperballs_cpu_shot` 0x079066). It also
  aims at the point between two of the player's balls that are within 44 px of each other
  (`bumperballs_cpu_pair_target` 0x07A8C2) *(ninth pass)*.

### Rounds and stages *(code, bank 1, ninth pass)*

- **Rolling.** A rolling ball loses 4 speed units a frame and stops below 64; a ball outside the
  table outline goes over the edge and falls (`bumperballs_move_balls` 0x079304). Balls within 22
  px knock each other on (`bumperballs_ball_collide` 0x0798FD, sfx 0x52 / 0x50).
- **Obstacles.** From stage 4 the table has holes, which swallow a ball, and bumpers, which throw
  it back (`bumperballs_collisions` 0x0797F6, `bumperballs_hit_obstacle` 0x07A4AD).
- **Round.** When everything is still, a side with no balls left loses the round; the computer's
  side is checked first, so if both run out at once the player wins (`bumperballs_balls_update`
  0x0B70C0). Otherwise the turn passes after 20 frames.
- **Stage.** Two round wins take the stage (the stars on the HUD cards count them *(inferred)*).
  There are **8 stages**, then all clear; losing a stage is game over and back to the menu
  (`bumperballs_round_end` 0x0B6B7D).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the pointer *(observed)*; with a ball selected, Left / Right turn the aim *(observed)* |
| A | select a ball; press again for the power bar, hold, release to shoot *(observed, code)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

STAGE 1 → ROUND 1 → play *(observed)*. Round end was not reached in play; in code two round wins
take a stage and there are 8 stages *(code, see Rules)*.

## Graphics

*(observed)* A table made of pastel jigsaw pieces in an octagonal green frame, on a sunny meadow; glossy balls with a swirl.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 66 -f 2400`, no input)* Sample starts per 300 frames: 85, 83, 87, 103, 109, 95, 92, 82;
27 distinct waves; most started: 0x1E7AFF, 0x1E0A4F, 0x1B5C93. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 1)* `bumperballs_main` (0x0C7154) is the per-frame handler; `bumperballs_init`
(0x0C6E48) runs on entry (calls the set-up routine 0x0B4A6A).

| Routine or RAM | Address | Role |
|---|---|---|
| `bumperballs_reset_round` | 0x0782B5 | player's turn, no ball selected, aim 0x10E |
| `bumperballs_turn_update` | 0x0788D8 | player phase 0 pointer / 1 aim / 2 power, or the computer's shot |
| `bumperballs_move_pointer` / `bumperballs_ball_at_point` | 0x07892C / 0x078BE7 | hand pointer; ball within 11 px |
| `bumperballs_aim_input` / `bumperballs_turn_aim` | 0x078CCA / 0x078CE7 | A to power; Left/Right turn 2–10° a step |
| `bumperballs_power_input` / `bumperballs_shoot_ball` | 0x078F05 / 0x078F84 | power bar, release to shoot |
| `bumperballs_cpu_shot` | 0x079066 | computer's shot |
| `bumperballs_nearest_ball` / `bumperballs_pick_random_ball` | 0x07AA8A / 0x07AAEF | nearest ball; random ball of a side |
| `bumperballs_draw_pointer` / `_bracket` / `_aim_line` / `_power_bar` | 0x0B7093 / 0x0B732B / 0x0B739D / 0x0B74AD | hand, bracket, dots every 10 px, bar |
| `bumperballs_move_balls` / `bumperballs_collisions` / `bumperballs_hit_obstacle` | 0x079304 / 0x0797F6 / 0x07A4AD | friction, falling off / ball and obstacle hits / holes and bumpers |
| `bumperballs_cpu_pair_target` | 0x07A8C2 | the point between two close player balls |
| `bumperballs_balls_update` / `bumperballs_round_end` | 0x0B70C0 / 0x0B6B7D | round result / two wins take the stage; 8 stages |
| [0x1650] + 0x11 × ball | RAM | ball records (position and speed 32-bit, moving flag) |
| [0x1722] / [0x171D] / [0x1726] / [0x1721] / [0x1603] | RAM | player / computer balls left; player / computer round wins; stage 0–7 |
| [0x1608] / [0x1602] / [0x1633] / [0x1638] / [0x1634] | RAM | turn (1 player, 2 balls moving) / phase / selected ball / aim in degrees / power 1–10 |
| [0x1647] / [0x1648] | RAM | pointer x / y |

## Open questions

- (Answered: the computer shoots as soon as the player's balls stop *(observed, code)*.)
- Whether the HUD stars are the round wins (two take a stage *(code)*).
