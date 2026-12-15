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
  arrow signpost at the start, and a tall yellow block. The block is a **pole**, not the exit
  *(eleventh pass; see Rules)*.
- Each coin shows "+10" and adds 10 points; the counter goes to 1/2.
- The ball can be destroyed: it shattered at about frame 2100 and burst in a red splash at frame
  2400. It then restarts at the signpost with **0/2** and **SCORE 0000** again, so the stage
  restarts from scratch.
- Neither coin pair was completed and no exit was reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, says the ball bursts in dangerous areas, and that every golden
object must be collected before the stage can be passed.

### Rules *(code, bank 3, sixth pass)*

- **Stages.** **Five** stages ([0x1606] 1–5; the per-stage tables 0xC0FF–0xC126 have five
  entries); each sets the coins needed ([0x17FB]: 2, 4, 6 or 9) and an exit cell
  (`madball_setup_stage` 0x0A5B7B). After the fifth the game fades out and exits to the menu
  (`madball_stage_clear` 0x0A591F, sfx 0x3B; the test `[0x1606]` < 5 at 0x0A5994). An earlier
  version of this article said six stages; that was wrong. *(Observed: with the stage poked to 4
  and the stage-clear state forced at frame 310, stage 5 loaded with a 0/4 coin counter; with the
  stage poked to 5, the game reached `exit_to_catalog` (0x0A5A7E) at frame 471.)*
- **Rolling.** Left/Right change the ball's x speed by 2, up to ±8; **Up** on the ground jumps
  (y speed −0x0D, sfx 0x3E) (`madball_ball_input` 0x0A603E). A is not read.
- **Coins.** A coin within 0x14 px of the ball in x and y (`madball_touch_coins` 0x0B652C) plays sfx 0x40 and adds its points (table 0xBD07; +10 observed)
  to SCORE and to the stage's own tally [0x1609] (`madball_take_coins` 0x0B65A9).
- **Exit.** When all the coins are taken and the ball is within 0x0C px of the exit cell, the stage
  is cleared (`madball_check_fall_and_exit` 0x08890F). The exit is marked by a round wooden sign
  with an X on a post, sprite 0x78 frame 1 (`madball_draw_signs` 0x092067) *(observed: with the
  exit cell [0x167F] / [0x1680] poked from (0x3F, 0x30) to (0x19, 0x30), the sign appeared beside
  the start)*. An earlier version of this article took the tall yellow block for the exit; it is
  not (next item).
- **The pole** *(eleventh pass)*. The tall yellow block of stage 1 is a pole, sprite 0x75 frame 1,
  the only one in the game (one entry in the per-stage counts at 0xC11D, on stage 1), drawn by
  `madball_draw_poles` (0x092D1E) *(observed: with 0x092D1E patched to return, the block goes;
  frame 199 with Right held)*. Its cell is (0x2D, 0x31) ([0x1DB1] / [0x1DB2]), not the exit
  cell (0x3F, 0x30) *(observed with `MYAC_WATCH`)*. A ball that lands on its round top slides off
  sideways and falls (`madball_slide_off_pole` 0x088C6D) *(code)*.
- **Bursting.** The ball bursts (state 9) when it falls below the map's bottom row (sfx 0x41,
  0x08890F) or comes within reach of one of the 15 hazard records (sfx 0x3F,
  `madball_check_hazards` 0x0B5CDF). The hazards are sprite set 0x98 in two kinds that keep to
  odd or even animation frames, inferred to be two facings (`madball_spawn_hazard` 0x0B5D98,
  `madball_draw_hazards` 0x092C9C). After the burst
  animation the stage restarts and SCORE loses the points won in that stage
  (`madball_retry_stage` 0x0A5A83), which is why SCORE went back to 0000 on stage 1.
- **Ground.** On the ground the ball's x speed moves one step towards 0 each frame; ball states
  5 and 6 push it left or right by 1 per frame (`madball_ball_drag` 0x086E31).
- **Slopes** *(eleventh pass)*. States 5 and 6 are rolling over slopes: state 5 on kind-2 blocks,
  state 6 on kind-3 blocks; the ball follows a rising profile across the block and goes back to
  state 0 off it (`madball_roll_on_slopes` 0x0A7502) *(code; that the two kinds slope opposite
  ways is inferred from the profile and the ±1 push)*.
- **Updrafts.** Stages 2 and 4 have updrafts, drawn semi-transparent (sprite set 0xAF): a falling
  ball near one goes to state 3 and is carried up at up to 6 px per frame
  (`madball_check_updrafts` 0x0B644A, `madball_updraft_lift` 0x0B64D4; "updraft" is *inferred*
  from this).
- **Torches.** The flaming wall torches (sprite set 0x5B, two records) are only decoration
  (`madball_draw_torches` 0x0927E4; one seen on stage 3 by the eighth naming pass).
- **Special modes.** Ball state 7 has its own four-direction input
  (`madball_ball_input_mode7` 0x0A3A5C); what puts the ball in it was not seen.

- *(Tenth pass.)* **Ball state 7**: on stage 3, a ball within 0x27 pixels of a special object
  ([0x1856]) is pulled to it and then moves in four directions (`madball_enter_mode7` 0x0A3293)
  *(code; not seen on screen)*. Near the object, sloped walls set the ball's x speed so that it
  stays clear of them (`madball_mode7_wall_push` 0x0A3447) *(code; not certain)*.
- **Stage 5** has a yellow moving platform the ball can ride and be crushed by
  (`madball_update_platforms` 0x098B53, `madball_ride_platform` 0x0991B5,
  `madball_platform_crush` 0x099580) and a big round boulder that the ball pushes, which takes
  half the ball's speed (`madball_push_boulder` 0x0974BA) *(code; both observed by patching their
  drawing out)*. *(Eleventh pass, code.)* An object at cell (0x23, 0x25), drawn with sprite 0x67
  frame 2 plus sprite 0x75 frame 2 while it is pressed (`madball_draw_stage5_switch` 0x092FB2),
  is set ([0x1869] = 1) while the boulder rests on it or the ball stands on it within 0x30 px;
  that starts platform 0 ([0x183F] = 1) (`madball_check_stage5_switch` 0x088A2D). That it is a
  switch is *inferred*; it was not seen on screen. The boulder rolls off the end of a ledge with
  its speed rising one unit a frame to at most 8 (`madball_boulder_off_ledge` 0x098661; ledge
  ends found by `madball_ball_at_ledge_end` 0x0990FA). Platform 0 pushes the ball sideways (and
  the boulder with it, when they touch) as it moves up or down onto them; the other platforms
  push the ball up or down (`madball_push_out_of_platforms` 0x099982,
  `madball_platform_push_ball` 0x099B50). **Stage 3** has two random movers that stop the ball on contact
  (`madball_update_stage3_movers` 0x0A9A21, `madball_stage3_movers_vs_ball` 0x0AA340) *(code)*.
- The exit cell is marked with sprite set 0x78 frame 1; frame 0 is the arrow sign at the start
  (`madball_draw_signs` 0x092067) *(code; the arrow and the X sign observed)*.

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
| `madball_take_coins` / `madball_touch_coins` | 0x0B65A9 / 0x0B652C | coins and points / coin within 0x14 px |
| `madball_ball_drag` | 0x086E31 | ground slowdown; states 5/6 push |
| `madball_roll_on_slopes` | 0x0A7502 | states 5 / 6: rolling over kind-2 / kind-3 slope blocks |
| `madball_draw_poles` / `madball_slide_off_pole` | 0x092D1E / 0x088C6D | the stage 1 pole (sprite 0x75 frame 1) / sliding off its top |
| `madball_check_stage5_switch` / `madball_draw_stage5_switch` | 0x088A2D / 0x092FB2 | stage 5 switch (inferred) that starts platform 0 |
| `madball_boulder_off_ledge` / `madball_push_out_of_platforms` / `madball_platform_push_ball` | 0x098661 / 0x099982 / 0x099B50 | stage 5 boulder and platform pushes |
| `madball_mode7_wall_push` | 0x0A3447 | stage 3 state 7: keeps the ball off sloped walls |
| `madball_spawn_hazard` / `madball_draw_hazards` | 0x0B5D98 / 0x092C9C | the 15 hazards, sprite 0x98 |
| `madball_check_updrafts` / `madball_updraft_lift` / `madball_draw_updrafts` | 0x0B644A / 0x0B64D4 / 0x09291D | updrafts on stages 2 and 4 |
| `madball_draw_torches` | 0x0927E4 | wall torches (decoration) |
| `madball_draw_ball` / `madball_draw_burst` / `madball_draw_hud` | 0x0918B0 / 0x092DEE / 0x092E77 | drawing |
| [0x1605] / [0x1606] / [0x1609] | RAM | SCORE / stage / points won in this stage |
| [0x1607] | RAM | ball state (0 ground, 1 falling, 2 rising, 3 carried up, 5/6 on a slope, 7 pulled, 9 bursting) |
| [0x167D] / [0x167E], [0x167F] / [0x1680] | RAM | start cell (0x15, 0x30 on stage 1) / exit cell (0x3F, 0x30) |
| [0x186D] / [0x17FB] | RAM | coins taken / coins needed |
| `madball_enter_mode7` | 0x0A3293 | ball state 7: pulled to a special object on stage 3 |
| `madball_update_platforms` / `madball_ride_platform` / `madball_platform_crush` / `madball_push_boulder` | 0x098B53 / 0x0991B5 / 0x099580 / 0x0974BA | stage 5 platform and boulder |
| `madball_update_stage3_movers` / `madball_stage3_movers_vs_ball` | 0x0A9A21 / 0x0AA340 | stage 3 movers |
| `madball_draw_signs` | 0x092067 | start arrow (frame 0) and exit mark (frame 1) |

## Open questions

- (Answered: the 15 hazards are sprite set 0x98 *(code)*; which picture that is was not looked at.)
- What the stage 5 switch looks like (not seen on screen). (Answered: the yellow block is a pole,
  not the exit; the exit is the X sign, sprite 0x78 frame 1 *(observed)*; ball state 7 is the
  stage-3 pull to a special object *(code)*.)
