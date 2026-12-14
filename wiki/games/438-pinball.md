# Pinball (PINBALL)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 438 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → RELAX, entry 23 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 438` |

A one-screen pinball table set in a fenced garden, with dogs, balloons and other targets.
Program 0x52 also runs [Fish Killer](430-fish-killer.md), [Icecream](435-icecream.md),
[Polar Bear](439-polar-bear.md), [Color Stone Loops](442-color-stone-loops.md) and other Mini
Games.

Code entry points *(code, bank 5)*: case 438 of the program's main switch, at 0x08FD03, calls
**`pinball_main` (0x027E5E)**, then the frame wait with argument 2 (call at 0x08FD0C).

## Gameplay

*(observed)*

- HUD: a five-digit score at top left (shown as 00'000) and a heart with **05** at top right
  (balls left; confirmed in code, see below).
- The table is a round lawn inside a wooden fence, seen from above at an angle. Two blue flippers
  sit at the bottom. Targets: a blue vase with a plant at the top centre, two hanging shovels
  (or spade-shaped kickers) at the top left and right, a blue and a pink balloon, a red star, and
  two or three Pomeranian dogs that walk about the lawn.
- A large white number ("1", then "3") was shown over the vase at the start; its meaning was not
  determined.
- The ball is a small purple marble. Hitting targets scored **+10** and **+20** (shown at the hit).
  A ball lost past the flippers costs one heart.
- With no input the balls drained one after another (05 → 00, score 220) and the game returned
  to the main menu (log: frame 1 850); with flipper presses it lasted until frame 2 364. No
  game-over text was caught at the dump interval used.

- *(Tenth pass, code.)* A wall bounces the ball only when it moves into the wall (its velocity's
  dot product with the wall normal is not positive); the velocity is then mirrored about the wall,
  with sfx 0x4B (`pinball_ball_leaving_wall` 0x026C00, `pinball_reflect_velocity` 0x026DDC).

## Controls

| Button | Action |
|--------|--------|
| Left or A | left flipper (sound 0x4C) *(code, `pinball_read_flippers` 0x02780D; a raised flipper was observed during the scripted presses)* |
| Right or B | right flipper *(code)* |
| Up, Down | not read by the flipper routine *(code)*; a launch key was not found |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play → (balls gone) → main menu *(observed)*.

From the code *(bank 5)*: the state [0x1605] runs from 0x258 (600) upward: 0x258 stage set-up (the
stage [0x160B] starts at −1 and is raised to 0), 0x25E STAGE banner (STAGE and the number
[0x160B] + 1 blink for 45 frames, then an animation and sound 0x49), 0x259 play, 0x25D/0x25F/0x260
messages that lead to the next stage (0x258) or out to the menu (0x25B) (`pinball_main` 0x027E5E,
`pinball_stage_banner` 0x027D39, `pinball_msg_then_next` 0x027DF3). The large "1" seen over the
vase at the start is probably this STAGE number *(inferred)*.

*(Eighth pass, code.)* A stage is cleared when the score goes above the stage's target, read from a
per-stage table (data 0xE1F2): message 3 and sfx 0x4D, then the next stage; on stage 4, the last,
message 2 and sfx 8 instead (`pinball_update_objects` 0x05C2E1). The game starts with 4 balls and
every stage set-up adds one, so stage 1 has 5 (the heart's **05**) and each new stage one more
(`pinball_init` 0x026395, `pinball_stage_objects_init` 0x026447). There is no launch key: a new
ball is placed at (0x82, 0x96) with an upward start speed (`pinball_ball_reset` 0x026724). When
the last ball drains, message 0 and sfx 0x3C (game over) lead to the menu (`pinball_ball_update`
0x027137). Each table object runs a handler chosen by its sprite; most are bumpers that push the
ball away with sfx 0x4A and score, and some score without a bounce (for example sprite 0x1B,
0x05BB6E).

*(Ninth pass.)* Stage 1's objects by sprite, matched with a RAM dump taken at the moment of scoring
*(observed by the naming pass: frame 843, +20 at the blue balloon)*:

| Sprite | Stage 1 object | Handler | On contact *(code)* |
|---|---|---|---|
| 0x5C | the plant pot | `pinball_bumper_5c` 0x059EF3 | bounce (`pinball_vec_scale`), sfx 0x4A, points from the table at 0xE1BA, pop-up |
| 0x6A | the two shovels | `pinball_bumper_6a` 0x05A44E | as 0x5C |
| 0x32 | the two dogs | `pinball_bumper_32` 0x05A646 | as 0x5C, with more states |
| 0x1B | the blue balloon | `pinball_target_1b` 0x05BB6E | points, sfx 0x4A, no bounce |
| 0x72 | the pink balloon | `pinball_target_72` 0x05BE21 | as 0x1B |
| 8 | the red star | `pinball_target_08` 0x05C08E | points, no bounce; then animates through states 3–4 |

## Graphics

*(observed)* A bright garden: trees behind a dark wooden picket fence, a green lawn, cartoon dogs,
balloons, and pink outlined score digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 250–330 sample starts per 500 frames during play.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `pinball_main` | 0x027E5E | per-frame handler; switch on [0x1605] − 0x258 |
| `pinball_init` | 0x026395 | state 0x258, stage −1, [0x160C] = 4, music 14 |
| `pinball_stage_setup` | 0x0267CE | stage + 1, table objects |
| `pinball_stage_banner` | 0x027D39 | STAGE n |
| `pinball_play` | 0x027D29 | flippers, ball (sub_05C2E1), drawing |
| `pinball_read_flippers` | 0x02780D | Left/A and Right/B |
| `pinball_msg_then_next` | 0x027DF3 | messages, next stage or exit |
| `pinball_update_objects` | 0x05C2E1 | object handlers by sprite; stage clear above the target |
| `pinball_stage_objects_init` | 0x026447 | ball + 1, stage target and object count |
| `pinball_bumper_5c` / `_6a` / `_32` | 0x059EF3 / 0x05A44E / 0x05A646 | bouncing objects (pot, shovels, dogs on stage 1) |
| `pinball_target_1b` / `_72` / `_08` | 0x05BB6E / 0x05BE21 / 0x05C08E | scoring objects without a bounce (balloons, star) |
| `pinball_ball_reset` / `pinball_ball_update` | 0x026724 / 0x027137 | new ball with a start speed / walls, flippers, drain |
| [0x160C] / [0x1609]–[0x160A] | RAM | balls / stage target (32-bit) |
| [0x1602] | RAM | fade request (0x3DE in, 0x3DF out) |
| [0x1605] | RAM | state (0x258–0x260) |
| [0x160B] | RAM | stage, 0-based |
| [0x1610] | RAM | message frame |
| [0x1616]–[0x1619] | RAM | flipper states |
| `pinball_ball_leaving_wall` / `pinball_reflect_velocity` | 0x026C00 / 0x026DDC | no bounce when moving away from a wall / mirror the velocity, sfx 0x4B |

## Open questions

- The stage targets' values (table 0xE1F2) and what the "3" over the vase means. (Answered: no
  launch key; a score above the stage's target clears it; 4 stages *(code)*.)
