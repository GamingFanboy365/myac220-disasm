# Mad Ball

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 289 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | Mini Game → ACTION, entry 25 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 289` |

A side-view puzzle platformer in a dark dungeon: a red ball with eyes rolls and jumps along stone
ledges collecting gold coins *(observed)*.

Program 0x32 is shared with 7 other games: [Ice Hockey](029-ice-hockey.md), [Curling](030-curling.md), [Jumping Ball](288-jumping-ball.md), [Glide Object](291-glide-object.md), [City Battle](292-city-battle.md), Tower Defense, [Submarine](294-submarine.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 289 at 0x0B3CFF calls **`madball_main` (0x0A521C)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 389 at 0x0B3D0D runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD at the bottom: **STAGE 1**, a coin icon with **0/2**, and **SCORE 0000**.
- The view follows the ball through olive-green brick corridors with wall torches, a wooden
  arrow signpost at the start, and a tall yellow block (a door or goal, *inferred*).
- Each coin shows "+10" and adds 10 points; the counter goes to 1/2.
- The ball can be destroyed: it shattered at about frame 2100 and burst in a red splash at frame
  2400. It then restarts at the signpost with **0/2** and **SCORE 0000** again, so the stage
  restarts from scratch.
- Neither coin pair was completed and no exit was reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, says the ball bursts in dangerous areas, and that every golden
object must be collected before the stage can be passed.

### Rules *(code, bank 3, sixth pass)*

- **Stages.** Six stages; each sets the coins needed ([0x17FB]: 2, 4, 6 or 9) and an exit cell
  (`madball_setup_stage` 0x0A5B7B). After the sixth the game fades out and exits to the menu
  (`madball_stage_clear` 0x0A591F, sfx 0x3B).
- **Rolling.** Left/Right change the ball's x speed by 2, up to ±8; **Up** on the ground jumps
  (y speed −0x0D, sfx 0x3E) (`madball_ball_input` 0x0A603E). A is not read.
- **Coins.** A coin near the ball plays sfx 0x40 and adds its points (table 0xBD07; +10 observed)
  to SCORE and to the stage's own tally [0x1609] (`madball_take_coins` 0x0B65A9).
- **Exit.** When all the coins are taken and the ball is within 0x0C px of the exit cell, the stage
  is cleared (`madball_check_fall_and_exit` 0x08890F). The tall yellow block is probably that exit
  *(inferred; not reached in play)*.
- **Bursting.** The ball bursts (state 9) when it falls below the map's bottom row (sfx 0x41,
  0x08890F) or comes within reach of one of the 15 hazard records (sfx 0x3F,
  `madball_check_hazards` 0x0B5CDF; what the hazards look like was not pinned). After the burst
  animation the stage restarts and SCORE loses the points won in that stage
  (`madball_retry_stage` 0x0A5A83), which is why SCORE went back to 0000 on stage 1.
- **Special modes.** Ball state 7 has its own four-direction input
  (`madball_ball_input_mode7` 0x0A3A5C); what puts the ball in it was not seen.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | roll *(observed)* |
| Up | jump *(code, 0x0A603E; observed: with Up held for 5 frames at frames 400 and 550 the ball state [0x1607] went to 2, rising, both times)* |
| A | nothing *(code; observed: the same presses with A never left the ground)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once; restart after the ball bursts *(observed)*. States [0x1604]: 0 load stage,
1 stage banner, 2 play, 3 stage clear, 4 retry (table 0xC127) *(code)*.

## Graphics

*(observed)* Dim brick walls in olive tones, thin stone ledges, flickering torches; the ball is a
glossy red sprite with big eyes; red splash and shard animations when it bursts.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 66–78 sample starts per 300 frames throughout. Most started
waves: 0x1D13D0, 0x1ABD76, 0x1AF5A2.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).
- On a burst the stage restarts and its points are taken off SCORE (earlier stages' points stay)
  *(code)*.

### Code map

*(code, bank 3)* `madball_main` (0x0A521C) is the per-frame handler; `madball_init` (0x0A52B6)
runs on entry (music 0x11); `madball_draw_sprite_pair` (0x091850) is its drawing wrapper.

| Routine or RAM | Address | Role |
|---|---|---|
| `madball_load_stage` / `madball_stage_intro` | 0x0A546D / 0x0A5859 | states 0–1: stage data, banner |
| `madball_setup_stage` | 0x0A5B7B | ball, view, coins needed, exit cell, objects |
| `madball_play` | 0x0A5AA7 | state 2: input, movement, objects, hazards, coins, HUD |
| `madball_stage_clear` / `madball_retry_stage` | 0x0A591F / 0x0A5A83 | states 3–4 |
| `madball_ball_input` / `madball_ball_input_mode7` | 0x0A603E / 0x0A3A5C | Left/Right/Up / the four-direction mode |
| `madball_move_ball` / `madball_scroll_view` | 0x0870B2 / 0x086F03 | speeds and view scrolling |
| `madball_fall` / `madball_rise` / `madball_map_collide` | 0x0A70EA / 0x0A7101 / 0x087F88 | falling, rising, map collision |
| `madball_check_fall_and_exit` / `madball_check_hazards` | 0x08890F / 0x0B5CDF | burst below the map or on a hazard; exit |
| `madball_take_coins` | 0x0B65A9 | coins and points |
| `madball_draw_ball` / `madball_draw_burst` / `madball_draw_hud` | 0x0918B0 / 0x092DEE / 0x092E77 | drawing |
| [0x1605] / [0x1606] / [0x1609] | RAM | SCORE / stage / points won in this stage |
| [0x1607] | RAM | ball state (0 ground, 1 falling, 2 rising, 9 bursting) |
| [0x186D] / [0x17FB] | RAM | coins taken / coins needed |

## Open questions

- What the 15 hazard records look like on screen. (A fall below the map and the hazards burst the
  ball *(code)*.)
- Whether the yellow block is the exit (the exit is a map cell reached once all coins are taken
  *(code)*), and what ball state 7 is.
