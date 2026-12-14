# Brick Blaster (BRICK BLASTER)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 50 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → RELAX, entry 6 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 50` |

A bat-and-ball brick game: a paddle at the bottom bounces a ball into a wall of bricks. This is
the Breakout formula (checked with a web search:
[Wikipedia, "Breakout (video game)"](https://en.wikipedia.org/wiki/Breakout_(video_game))); no
link between the two was checked. Program 0x11 also runs [Gather Eggs](052-gather-eggs.md),
[Pair Match](043-pair-match.md), [Forest Adventure](251-forest-adventure.md),
[Paper Planes](261-paper-planes.md) and other Mini Games; Super Brick (catalog 223, program 0x41)
is a separate brick game.

Code entry points *(code, bank 1)*: case 50 of the program's main switch, at 0x0C3AAE, calls
**`brickblaster_main` (0x065EE7)**, then the frame wait with argument 2 (call at 0x0C3AB7).

## Gameplay

*(observed)*

- HUD: **STAGE 01** and **LIFE 03** at the left, **SCORE** at the right. The playfield is a
  narrow well framed by metal pipes, over a night-time castle scene.
- Stage 1's wall is a lens-shaped block of pink, light-blue, red and green bricks.
- The ball starts resting on the paddle and is launched with A (with no input after the start the
  ball stayed on the paddle). Each brick hit gave **50** points.
- Falling capsules were seen: one marked "F", one marked "M", and plain purple and green ones.
  An earlier reading had all of them come from hit bricks; only the plain ones do (see
  Capsules below).

### Capsules

*(code, bank 1, tenth pass, unless marked)*

- **Plain capsules** (purple and green) come from destroyed bricks: rand(100) ≤ 30 (about 31 %),
  either colour at even odds, falling 2 pixels a frame; caught with the paddle they give 10 or 30
  points (`brickblaster_brick_drop_capsule` 0x063720, `brickblaster_apply_capsule` 0x06410D).
- **Letter capsules** do not come from bricks. Every 600 counts of the frame counter [0x1615]
  (`brickblaster_capsule_timer` 0x065C41) a hatch in the top pipe opens (sprite set 0xE8 at x
  0x55) and drops one at (100, −10) (`brickblaster_hatch_update` 0x065E78,
  `brickblaster_spawn_special_capsule` 0x065D05). *(observed)* With no input at all, so with the
  ball still on the paddle and no brick hit, a break on 0x065D05 stops at frame 106 and again at
  frame 1 306, and a break on the brick drop 0x063720 never stops in 700 frames; an "F" capsule
  falls from the top at frame 105.
- **Letter effects** (`brickblaster_apply_capsule` 0x06410D; the letters were observed by forcing
  each kind): **A** catch paddle (the ball sticks to the paddle and A releases it); **F** ball
  faster (speed level + 1, at most 2); **M** paddle shorter (long → normal → short); **G** paddle
  longer; **D** three balls; **S** ball slower (level − 1, at least 0).
- **Letter odds** (0x065D05): A 32 %, F 16 %, M 12 %, G 12 %, D 16 %, S 12 %. With two or more
  balls in play an S is redrawn among the others; at the slowest speed F comes 60 % of the time
  and S never.
- **Collecting:** any capsule is collected by catching it with the paddle (sfx 0x13); a letter
  capsule also by hitting it with the ball, which then bounces off at random
  (`brickblaster_capsules_update` 0x064375, `brickblaster_balls_update` 0x065095).

### Ball, paddle and bricks

*(code, bank 1, tenth pass)*

- **Ball speed** levels 0 / 1 / 2 are 160 / 230 / 300 sixty-fourths of a pixel a frame (2.5, 3.6
  and 4.7 pixels); a new ball starts at level 1 (`brickblaster_ball_launch_velocity` 0x065B37,
  `brickblaster_new_ball` 0x0648B5).
- **Paddle** half-widths 0x20 (long), 0x13 (normal) and 0x0F (short); walls at x 0x42 and 0xFF and
  the ceiling at y 0x0D (`brickblaster_obj_set_action` 0x063081, `brickblaster_paddle_move`
  0x063D3D, `brickblaster_balls_update` 0x065095).
- **50 points per brick hit, not per brick:** bricks of kinds 0 and 3 take 3 hits, kinds 1 and 2
  take 2, the others 1 (table 0x9BB0, `brickblaster_obj_anim_end` 0x0638BD). Every 10 000 points
  give one more life, up to 9 (`brickblaster_add_score` 0x0637EA).
- Losing the last ball breaks the paddle and costs a life; with no lives left, GAME OVER
  (`brickblaster_balls_update` 0x065095, `brickblaster_next_ball` 0x063859).
- **Stage layouts** (`brickblaster_build_wall` 0x06340A, `brickblaster_stage_layout` 0x06486E):
  12 columns of 16 × 8-pixel cells from (0x40, 0x1E). Stage 1 has 68 bricks, 2 has 64, 3 has 48,
  4 has 48 (16 of them moving up and down), 5 has 58, 6 has 77 (18 moving up and down), 7 has 84
  (18 moving sideways) and 8 has 104 (18 moving sideways, in both directions). There are 4
  background maps; stages 5–8 repeat those of 1–4 (`brickblaster_draw_background` 0x06481F).
- A lost ball costs one LIFE; at LIFE 00 "GAME OVER" appeared (score 200, about frame 1 000) and
  the game went back to the main menu (log: frame 1 116).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the paddle *(observed)* |
| A | launch the ball *(observed)* |
| B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play → GAME OVER → main menu *(observed)*. Stage clear was not reached in play.

In code *(bank 1)* there are **8 stages** ([0x160D] 0–7, `brickblaster_stage_cleared` 0x064A3C):
each clear shows a banner and sets up the next stage; after the eighth an all-clear banner blinks
for 240 frames and the game returns to the menu. Each stage has its own palette set (table
0x9BC6).

## Graphics

*(observed)* Glossy bevelled bricks, a metallic paddle with a red centre, chrome pipe walls, a dark
blue castle with lit windows behind, and blue/white gradient HUD lettering.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 160–210 sample starts per 500 frames during play, 17
distinct waves in the idle run.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- Score 50 per brick hit on stage 1 *(observed)*; bricks of some kinds take 2 or 3 hits *(code)*.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `brickblaster_main` / `brickblaster_init` | 0x065EE7 / 0x0647BB | per-frame handler / set-up on entry |
| `brickblaster_stage_reset` / `brickblaster_stage_show` | 0x06491B / 0x0649C4 | state 0: objects, palettes, playfield |
| `brickblaster_read_input` | 0x064B9E | paddle and launch |
| `brickblaster_stage_cleared` | 0x064A3C | next stage, or all clear after stage 8 |
| `brickblaster_check_game_over` | 0x064A96 | lives below 0 → GAME OVER |
| `brickblaster_draw_hud` | 0x0BAD22 | STAGE, SCORE, LIFE |
| `brickblaster_capsule_timer` / `brickblaster_hatch_update` / `brickblaster_spawn_special_capsule` | 0x065C41 / 0x065E78 / 0x065D05 | letter capsules from the hatch every 600 counts; letter odds |
| `brickblaster_brick_drop_capsule` | 0x063720 | plain capsules from destroyed bricks (31 %) |
| `brickblaster_apply_capsule` / `brickblaster_capsules_update` | 0x06410D / 0x064375 | capsule effects / falling, caught by the paddle |
| `brickblaster_balls_update` / `brickblaster_ball_launch_velocity` | 0x065095 / 0x065B37 | ball against bricks, capsules, walls and paddle / speed levels 160, 230, 300 |
| `brickblaster_build_wall` / `brickblaster_stage_layout` / `brickblaster_draw_background` | 0x06340A / 0x06486E / 0x06481F | stage layouts and backgrounds |
| `brickblaster_obj_anim_end` / `brickblaster_add_score` | 0x0638BD / 0x0637EA | 50 per brick hit / extra life every 10 000 |
| `brickblaster_banner_update` | 0x0BB083 | banner states 0–7 (intro, clear, game over, all clear) |
| [0x1600] | RAM | main state: 0 set-up, 1 play, 2 banner |
| [0x1601] | RAM | banner state 0–7 |
| [0x160D] | RAM | stage, 0-based (8 stages) |
| [0x160F] | RAM | lives |
| [0x1611]:[0x1612] | RAM | score |
| 0x16BC / 0x164C / 0x1684 | RAM | 0x78 objects / 4 / 3 (bricks, capsules, balls *(inferred)*) |

## Open questions

- (Answered: what each capsule does, and the layouts of stages 2–8 *(code, tenth pass)*.) Whether the A catch paddle and the D three balls were ever seen in play: not checked.
