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
score after ten frames and the end screen were not reached.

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

None found yet. Checked: all four heads are selectable.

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
| `bowling_swing_gauge` | 0x0203E6 | the vertical power gauge during the swing |
| `bowling_draw_hud` | 0x022BC5 | score sheet, player head, pin diagram |

## Open questions

- What decides the throw's power or spin: the moment A is released, or how long it is held?
- How many frames are in a game, and what screen ends it?
