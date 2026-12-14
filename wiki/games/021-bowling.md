# Bowling

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 21 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | Main menu carousel, entry 5 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 121 (program 0x01, the menu) |
| Start the game directly | `myac220emu ROM -c 21` |
| Start at the settings screen | `myac220emu ROM -c 121` |

First-person ten-pin bowling: the player sees a hand holding the ball at the foul line.

Code entry points *(code, bank 0)*: dispatch slot 21 → 0x0A175D, which calls **0x0276E9**
(per-frame routine) and then the frame wait 0x0A6E50 with argument 1 (runs every frame;
383 catalog reads in 400 frames *(observed)*). Settings slot 121 → 0x0A176B → **0x098EF5**.

## Gameplay

*(observed)* Each throw has three steps:

1. **Position**: blue arrows left and right of the ball; Left/Right move the ball along the
   foul line.
2. **Direction**: after A, a green fan appears above the ball with a needle that swings from side
   to side.
3. **Throw**: after a second A the hand swings the ball down and back up. If A is **held** through
   the swing, the ball is released and rolls down the lane; the view then cuts to a close view of
   the pins. If A is only tapped, the swing ends and the direction fan comes back without a throw.
   (Holding A from 300 to 360 after the first A at 250 threw; taps at 300, or every 15 frames, did
   not.)

HUD: a pin diagram at top left, the chosen head and a score sheet with frame numbers 1, 2, 3 … at
top right.

*(observed)* While A is held through the swing, a thin vertical meter rises beside the ball at
the bottom right of the lane view (seen at frames 340–360 of a run with A at 250 and A held
300–360).

### Rules and scoring

*(code, bank 0, ninth pass)*

- **Standard ten-pin scoring** (`bowling_score_ball` 0x0249CB): a strike (10 pins with the first
  ball) earns the next two balls as a bonus, a spare the next ball; the tenth frame gets a third
  ball after a strike or a spare. A strike or spare plays sfx 0x8A and 0x71.
- **Turns and the end:** after each frame the next player is up, and the game ends when the last
  player's frame number passes 9, i.e. after ten frames (`bowling_update` 0x025ACF).
- **States** (record +0x221, watched as RAM 0x1821 with the record at 0x1600): rack, lane view,
  aim, roll, close pin view, result (after 0x3C frames), then either a sweep of the fallen pins and
  the second ball, or the frame's message (for example "MISS"), a full sweep and a new rack
  *(observed with `MYAC_WATCH=1821`; state numbers in the code map)*.
- **Pin falls have a random part** (`bowling_pin_collisions` 0x026024): each pin that is hit falls
  in a random direction (rand 12) at a random speed (2–4). When record +0x211 is 7–9, extra pins
  can fall by chance (rand(100) thresholds), and a counter at +0x24B lowers that chance after
  repeats. What +0x211 counts was not followed.
- **The power meter.** 0x0274EF draws the vertical meter: a bar of sprite 0x264 that is (record
  +0x270) pixels high, stepped each frame by +0x272 toward +0x271 *(code)*. While A is held in the
  swing, `bowling_swing_gauge` (0x0203E6) sets the step to +2 toward 0x2E and, at the top, −2 back
  toward 0, so the bar rises and falls *(code; observed with `MYAC_WATCH=1872`: +0x272 = 2 at
  frame 334, −2 at 357, 0 at 361 when the ball is thrown)*. `bowling_swing_power_level`
  (0x02051C) turns +0x270 into a power level, +0x270 / 5 clamped to 1–9. With the routine patched
  to return at once (`MYAC_PATCH=0:0x027505=0xEE02`), the meter is missing during the swing and the
  throw that follows differs *(observed)*. The routine, `bowling_draw_power_meter` (it was once
  named `bowling_draw_meter_unused`, with a comment saying it is never called), is called by
  `bowling_draw_lane_view` at 0x02327E and 0x023296, and a break on 0x0274EF stops at frame 2
  *(observed)*.
- **Setting the pins** (state 2, `bowling_state_set_pins` 0x02451C): before each aim the
  pinsetter lowers the pins onto the deck; the pins' y offset counts up by 1 a frame and the
  pinsetter sprite follows in the last 7 frames, then state 3 (aim) *(code; observed in frames
  3–47 of `-c 21`)*.
- **Collisions**: pin and ball hits are equal-mass elastic collisions, in which the speeds along
  the line between the two centres are swapped (`bowling_elastic_collision` 0x020B73); the
  distance comes from a table square root (`bowling_sqrt32` 0x020000) *(code)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the ball along the line (position step) *(observed)* |
| A | position → direction; then hold A through the swing to throw *(observed)* |
| B | go back one step (direction fan → position arrows) *(observed)* |
| Up / Down | no visible effect *(observed)* |

For a second player the game reads other key codes: 0x10 Left, 0x11 Right, 0x12 A and 0x13 B in
place of 2, 3, 4 and 5 (`bowling_key_a` 0x0232C2, `bowling_key_right` 0x0232EB, `bowling_key_left`
0x023314, `bowling_key_b` 0x02333D; the player whose turn it is is game record + 0x215) *(code)*. How
those codes are produced on the one-pad unit is not known (see [Darts](027-darts.md), which uses
0x12 the same way).

## Settings screen

Title "BOWLING SETTINGS", one item *(observed)*: **CHOOSE YOUR HEAD**, four character heads in a
row (red cap, a girl with a green cap, an orange-haired character, a blond character in a blue
cap). The selected head is drawn larger. Left/Right (and also Up/Down in the test) move the
selection; A starts the game.

The chosen head appears beside the score sheet in play *(observed: the red-cap head after the
default)*.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x099921; the game
reads RAM 0x0001 at 0x02056C (same marker scheme as Tennis).

*(code, bank 0, fourth pass)* `bowling_read_handoff` (0x020556) sets the player count to hand-off
word 2 + 1 and, from words 3 and 4, a setting 0–3 for each player (by two switches;
`bowling_set_player_option` 0x02177E); without the block it plays one player with option 0. The
settings screen seen so far shows only CHOOSE YOUR HEAD, so the player count and the second
setting were not seen on screen; that the per-player setting is the head is *(inferred)*.

## Screens and modes

Settings → lane view (position / direction / swing) → pin view → next throw *(observed)*. The
game ends after ten frames *(code, `bowling_update` 0x025ACF)*; the end screen was not reached.

## Graphics

*(observed)* A pseudo-3D lane with neighbouring lanes, a pin deck at the far end, a large hand
and ball sprite (a pink ball with a yellow star) at the bottom, and the green direction fan.
The pin view is a separate close-up scene of the pin deck.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 21`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 57 distinct sprite images (4-bpp 49, 6-bpp 6,
8-bpp 2; most common sizes 32×32 (9), 16×32 (8), 8×8 (6)), 2 layer images and 3 meta-sprites. The
run starts the game directly, so it covers only the screens reached with that input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* The shared bank-0 start jingle (wave 0x0D0DF1),
then near silence: only short clicks (waves 0x0DD565 on the arrows, 0x0DD06F on A) in a run where
no ball was thrown. The rolling and pin sounds were not captured.

## Unused content

None found yet. Checked: all four heads are selectable. The ninth naming pass reported the meter
routine 0x0274EF as never called; it is called and draws the swing's power meter *(observed, see
Rules and scoring)*, so it is not unused content; it is now named `bowling_draw_power_meter`.

## Notes for ports

- Logic every frame (wait argument 1).
- The throw needs A held during the swing animation; a port that maps A as a press event only
  would never throw.
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378.

### Code map

*(code, bank 0)* The settings screen is one copy of the common settings template (state [0x1600]:
0 enter page, 1 page shown, 0xA back to the menu, 0xB start the game; values from 0x1602); the game
side has few named routines yet.

| Routine or RAM | Address | Role |
|---|---|---|
| `bowling_settings` | 0x098EF5 | settings screen (catalog 121): A/B page forward/back, Up/Down row, Left/Right value |
| `bowling_settings_write_handoff` | 0x09990D | writes 0x03E7, 0x0378 and the chosen values to RAM 0x0000.. |
| `bowling_main` | 0x0276E9 | per-frame game handler (screen 21) |
| `bowling_init_vars` | 0x020601 | first-frame set-up |
| `bowling_read_handoff` | 0x020556 | player count and per-player setting from the hand-off |
| `bowling_key_a` / `_right` / `_left` / `_b` | 0x0232C2 / 0x0232EB / 0x023314 / 0x02333D | keys of the player whose turn it is (player 2: 0x12, 0x11, 0x10, 0x13) |
| [0x217D] = 0x1600 | RAM | pointer to the game record; +0x1E6 a 10-entry pointer table (0x21-word items from +0x9C), +0x24D.. six-channel sound queue, +0x26D/+0x26E pending fade |
| `bowling_aim_step` | 0x023AAE | state 3: throw sub-steps at record +0x222 (0 position, 0x0A direction, 0x14 swing) |
| `bowling_swing_gauge` | 0x0203E6 | steps the power meter while A is held in the swing (+2 up to 0x2E, then −2) |
| `bowling_draw_power_meter` | 0x0274EF | draws the vertical power meter (+0x270 pixels high, sprite 0x264); called from `bowling_draw_lane_view` |
| `bowling_state_set_pins` | 0x02451C | state 2: the pinsetter lowers the pins |
| `bowling_elastic_collision` / `bowling_sqrt32` | 0x020B73 / 0x020000 | equal-mass elastic hit / table square root |
| `bowling_swing_power_level` | 0x02051C | power level = meter height / 5, 1–9 |
| `bowling_update` | 0x025ACF | state machine on +0x221 (table 0xE79E); next player, game over after frame 10 |
| `bowling_score_ball` | 0x0249CB | ten-pin scoring: strikes, spares, tenth-frame third ball |
| `bowling_pin_collisions` | 0x026024 | ball and pin hits, random fall direction and speed, extra random falls |
| record +0x221 / +0x270 / +0x271 / +0x272 | RAM | state (0 rack, 1 lane view load, 2 pins lowered, 3 aim, 4 roll, 5 pin view, 6 result wait, 7 frame over, 8 sweep, 9/0x0A sweep before the second ball, 0x0B game over) / meter height / target / step |
| `bowling_draw_hud` | 0x022BC5 | score sheet, player head, pin diagram |

## Open questions

- What decides the throw's power or spin? The meter rises and falls while A is held and its
  height gives a power level 1–9 *(code)*; how that level and the direction fan shape the roll
  was not followed.
- What screen ends the game? (Answered: ten frames *(code)*.)
