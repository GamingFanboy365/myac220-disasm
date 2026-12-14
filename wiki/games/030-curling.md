# Curling

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 30 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | Main menu carousel, entry 12 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 130 (program 0x01, the menu, in bank 0) |
| Start the game directly | `myac220emu ROM -c 30` |
| Start at the settings screen | `myac220emu ROM -c 130` |

One player against the computer, throwing stones in turn at a target. Program 0x32 is shared with
Ice Hockey and City Battle.

Code entry points *(code, bank 3)*:

- Start-up copies the catalog number to RAM 0x2155 at 0x0B5A30; getter 0x0B7135.
- The dispatcher at 0x0B3AD4 (table at CPU 0x800B) sends slot 30 to 0x0B3AFF, which calls
  **0x0AC036** and then the frame wait 0x0AFF98 with argument 2 (logic every second frame).
- Settings: slot 130 → 0x0A1842 → **0x0941DE** in bank 0.

## Gameplay

*(observed)*

- The HUD at the top left shows **1P** and **COM** scores (both 0 in the runs) and, beside each, a
  row of small markers that count the stones left.
- A turn starts behind the thrower, looking down the sheet. Pressing Left or Right switches to a
  top-down view of the house (the target circles) with a blue arrow from the bottom; A goes back
  to the thrower. *(Re-checked: with no input the thrower view stayed from frame 18 to frame 1500
  (state [0x163E] = 1 throughout); Left at frame 300 gave the house view (state 5, then 6 at frame
  320) and A at frame 500 the thrower view again (state 0 at 517, 1 at 536). An earlier note here
  said the view switched by itself; in that run input had been given.)*
- A vertical yellow bar appears next to the thrower; the thrower slides forward and releases the
  stone.
- The camera follows the stone down the sheet. Two brooms work in front of it. The house comes into
  view and the stone stops; a top-down house view shows where it lies.
- The computer then throws in the same way (red cap, cyan shirt, cyan stones; the player's stones
  are yellow).
- A full end and the scoring were not followed to the end in the runs (2 700 frames).

### Rules

*(code, bank 3, fourth pass, unless marked)*

- **One end of 8 stones a side.** The sides throw in turn; after the 16th throw the result banner
  follows and the game returns to the menu (`curling_next_throw_or_end` 0x0AC018,
  `curling_banner_states` 0x0A51F5). The HUD markers count the stones left.
- **Aim:** each turn starts at a random aim, 15 − rand(30) (`curling_setup_thrower_view`
  0x0AB63E); Left/Right turn it within −19..19, one step every 3 ticks, with a click (sfx 0x69)
  (`curling_draw_aim_arrow` 0x0A4F20). The first Left/Right press opens the top-down house view,
  where Left/Right held keep turning the arrow and A closes the view (`curling_aim_view_input`
  0x0ABEF7).
- **Power:** holding A starts the power bar, which runs up and down by 2 a tick between its ends;
  letting go throws with the power shown (`curling_read_throw_button` 0x06713B,
  `curling_power_gauge` 0x0A4857). *(observed: A held from frame 700 to 740 made the power
  [0x1656] count 0, 2, 4 … 0x16 every second frame from frame 720; the thrower then slid and
  released the stone and the follow view started at frame 924.)*
- **Sweeping:** while the stone slides, tapping A sweeps. The sweep rate is 3, 2 or 1 when the
  last tap was within 8, 16 or 24 ticks, else 0 (`curling_read_sweep_rate` 0x066AA3); it sets the
  brooms' speed and the sweep sounds (`curling_set_sweep_strength` 0x066BE9). *(observed: A tapped
  every 8 frames (4 ticks) from frame 1000 gave rate [0x1678] = 3 from frame 1002; after the last
  tap at 1600 it fell to 2, 1 and 0 at frames 1616, 1632 and 1648.)*
- **Stone physics** *(ninth pass)*. Positions and speeds are 32-bit with 6 fraction bits. Each
  frame the velocity takes the acceleration and the position the velocity (`curling_move_stones`
  0x068ED8). There is no friction until the stone passes z 0x4E200; from then on (and after a
  collision) the braking is 12 against the direction of motion (`curling_set_friction` 0x067BF6;
  that the stone keeps its release speed before that point is *(inferred)*: nothing else writes
  the acceleration).
- **How much sweeping helps** *(ninth pass)*: by the sweep strokes counted ([0x16E0]), friction is
  skipped one frame in 8 for 2–3 strokes, one in 6 for 4–5 and one in 4 for 6 or more; 0–1 strokes
  skip nothing (`curling_set_sweep_skip` 0x068DBD).
- **Out of play** *(ninth pass)*: a stone with |x| above 0x2BC0 or z beyond 0x5A938 is taken out
  of play, at once past a side, after a short countdown past the back (`curling_check_out_of_play`
  0x068DF4).
- **The sheet** *(ninth pass, from the line positions in the code, in z units / 64)*: near tee 350,
  near hog line 850, far hog line 4750, far tee 5500, back line 5718. In the house view a stone more
  than 75 pixels from the centre (0xA0, 0x64) is rated as outside the house when its reaction sound
  is chosen (`curling_rate_throw` 0x065B01).
- **The computer** picks a target and the power it needs at tick 40 of its turn and lets the bar
  run up to it (`curling_com_aim` 0x0ABE9A); it sweeps at a random rate (`curling_com_sweep_rate`
  0x066B40).
- **Scoring:** when all stones rest, each stone's distance to the house centre is measured and the
  stones are ranked (`curling_rank_stones` 0x065CC2); the scores count the ranked stones of each
  side (`curling_count_score` 0x06614F). Which of the ranked stones count was not
  read.
- **Result:** the banner shows win, lose or draw by the two scores, with sfx 0x30, 0x31 or 0x77
  (`curling_banner_result_setup` 0x0A4D2C; which sound goes with which result is not pinned).
- **Two players:** the settings hand-over sets a two-player flag [0x1641]
  (`curling_read_handoff` 0x0AB4AE); then the second player uses the second pad's key codes
  (0x10/0x11 for Left/Right, 0x14 for A) instead of the computer. The settings screen seen so far
  offers no two-player choice *(observed)*, so how [0x1641] is set was not found.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | aim; the first press opens the top-down house view *(observed)*; aim range −19..19 *(code)* |
| A | in the house view: back to the thrower *(observed)*; in the thrower view: hold for the power bar, release to throw *(observed)* |
| A (tapped) during the slide | sweep; faster tapping sweeps harder *(observed: sweep rate 3 with a tap every 8 frames; code)* |
| B | not read by the throw or sweep routines *(code)* |

## Settings screen

Title "CURLING SETTINGS" *(observed)*:

- **CHOOSE TEAM**: four heads (red cap, blue cap, orange, green cap; the same heads as Bowling and
  Ice Hockey).
- **CHOOSE DIFFICULTY**: EASY / MEDIUM / HARD, changed with Left/Right.
- Footer: SELECT, A OK, B BACK.

With the blue head the player's thrower wore a blue cap and purple shirt, the same as the `-c 30`
default *(observed)*. The effect of the difficulty was not measured.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x094DAE (bank 0);
the game reads RAM 0x0001 at 0x0AB4C3 (bank 3).

## Screens and modes

Settings → thrower view → (Left/Right) house view for aiming → (A) thrower view → throw → stone
follow → house view → computer's turn *(observed)*. In code the state [0x163E] is −10 set-up, −9
banners, 0 thrower view set-up, 1 throw, 5/6 aiming in the house view, 7 follow-view set-up, 2
stone follow with sweeping, 30 wait, 3/4 house view after the throw (A there passes the turn); after
the 16th throw the result banner ends the game *(code, table 0xCA82)*. End-of-game screens were not
reached in play.

## Graphics

*(observed)*

- Thrower view: a stadium backdrop with stands, a large screen and a sky, the sheet in
  perspective with blue V-shaped markings and a near house ring.
- Follow view: a white sheet with blue side markings, a red line and the brooms.
- Top-down house view: red and blue rings on grey ice with dark side panels.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 30`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 89 distinct sprite images (2-bpp 20, 4-bpp 42,
6-bpp 27; most common sizes 64×16 (16), 64×8 (9), 16×16 (9)), 2 layer images and no meta-sprites.
The run starts the game directly, so it covers only the screens reached with that input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Wave 0x122951 is started about 25 times (a short
repeating sample), wave 0x197B33 plays at the start, and short effects (0x182C2F, 0x182D03 and
others) accompany the throws. The recorded level is higher while a stone is moving.

## Unused content

None found yet. Checked: all four teams and the three difficulty values are selectable.

## Notes for ports

- Logic every second frame (wait argument 2).
- The house view for aiming opens only on a Left/Right press *(observed)*.
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378.

### Code map

*(code, bank 3)* `curling_main` (0x0AC036) is the per-frame handler; `curling_clear_work_ram`
(0x0AB4F6) and `curling_init_graphics` (0x0ABFB6) run on entry.

| Routine or RAM | Address | Role |
|---|---|---|
| `curling_setup_thrower_view` | 0x0AB63E | thrower view; random start aim |
| `curling_next_throw_or_end` | 0x0AC018 | after 16 throws the result banner |
| `curling_banner_states` / `curling_banner_result_setup` | 0x0A51F5 / 0x0A4D2C | start and result banners |
| `curling_player_aim_input` / `curling_aim_view_input` | 0x0ABD8E / 0x0ABEF7 | aim keys; house view for aiming |
| `curling_read_throw_button` / `curling_power_gauge` | 0x06713B / 0x0A4857 | A hold/release; power bar ±2 |
| `curling_update_thrower` / `curling_release_stone` | 0x066A1F / 0x0667EC | slide and release |
| `curling_read_sweep_rate` / `curling_set_sweep_strength` | 0x066AA3 / 0x066BE9 | tap rate 3/2/1; broom strength |
| `curling_com_aim` / `curling_com_sweep_rate` | 0x0ABE9A / 0x066B40 | computer's throw and sweeping |
| `curling_move_stones` / `curling_collide_pair` | 0x068ED8 / 0x067FA4 | stone motion and knocks |
| `curling_set_friction` / `curling_set_sweep_skip` | 0x067BF6 / 0x068DBD | braking 12 from z 0x4E200 / sweeping skips friction 1 frame in 8, 6 or 4 |
| `curling_check_out_of_play` | 0x068DF4 | out past |x| 0x2BC0 or z 0x5A938 |
| `curling_rate_throw` | 0x065B01 | house view: outside 75 px, nearest, or else; picks the reaction sound |
| `curling_rank_stones` / `curling_count_score` | 0x065CC2 / 0x06614F | distances to the house centre (0xA0, 0x6E); scores |
| `curling_house_view_input` | 0x0ABBD3 | A passes the turn |
| `curling_read_handoff` | 0x0AB4AE | settings words 2–5 → [0x1641], [0x1642], [0x1653], [0x1654] |
| [0x163E] | RAM | state (table 0xCA82) |
| [0x1651] / [0x1641] | RAM | side to throw / two-player flag |
| [0x1664] / [0x1665] / [0x16E4] | RAM | stones thrown by each side (max 8) / throws so far |
| [0x167C] / [0x1656] / [0x1678] | RAM | aim / power / sweep rate |
| [0x164F] / [0x1650] | RAM | 1P / COM score |

## Open questions

- Whether the stone curls. (Answered: sweeping skips friction one frame in 8, 6 or 4 *(code)*.)
- The exact scoring rule after the ranking.
- Effect of the difficulty setting (one of the hand-over words [0x1642]/[0x1653]/[0x1654]
  *(inferred)*).
- (Answered: one end of 8 stones a side; A hold/release for power; tapping A sweeps.)
