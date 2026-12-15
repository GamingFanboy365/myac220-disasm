# Baseball

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 11 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | Main menu carousel, entry 3 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 111 (program 0x01, the menu) |
| Start the game directly | `myac220emu ROM -c 11` |
| Start at the settings screen | `myac220emu ROM -c 111` |

A batting game seen from behind the batter.

Code entry points *(code, bank 0)*: dispatch slot 11 → 0x0A1641, which calls **0x065686** (per-frame
routine) and then the frame wait 0x0A6E50 with argument **2**. The catalog getter is read 192
times in 400 frames, so the game logic runs every second frame *(observed)*. Settings slot 111 →
0x0A1652 → **0x09AC8B**.

## Gameplay

*(observed)* The batter (red helmet by default) stands at the plate, the pitcher on the mound, the
infield behind. HUD: a base diamond with S / B / O lamps at top left, "INNINGS 1/9" (with the
default settings), a two-team score box, and a column of four batting icons at the right.

- Before each pitch the batting type is chosen in the right-hand column. Its labels are
  **POWER**, **LINE DRIVE**, **GROUND** and **MAGIC**; the label of the highlighted type is shown
  beside the column.
- With no input the pitcher never pitches: the selector stays up (checked for about 90 s).
- After A, pitches come in. "STRIKE!", "STRIKE OUT!" and a short dark fade between batters were
  seen. A hit was not achieved in the scripted runs.
- Only batting was seen in about 45 s of play. The eighth naming pass ran longer: in a 9 000-frame
  run with A every 25 frames the sides changed at frame 3 697, the player then pitched and fielded,
  and the computer had scored 2 runs by frame 8 850 *(observed)*. So the player bats, pitches and
  fields.
- The tenth naming pass saw "STRIKE !" at frame 1 130 and the "HOME" banner at frame 6 467 of a
  `-c 11` run with A every 30 frames, and "FOUL BALL!" in the field view at frame 520 of a run with
  A every 30 frames and Left held *(observed)*.

### Rules *(code, bank 0, eighth pass)*

- **Game states** [0x1830] (table 0xC75A): when the player bats, 0 enter the batting view, −1
  choose the batting type, 1 wind-up, 2 pitch and swing, 3 batted ball, 4 field view, 5 ball in
  play, 6 play over; when the computer bats, 7 enter the pitching view
  (`baseball_enter_pitching` 0x0639D2), −7 choose the pitch (`baseball_select_pitch_type`
  0x075EDC; its column reads "FAST" among others), 8 the pitch, 9 the batted ball, then 4, 5, 6;
  0x14 / 0x15 game over, 0x16 change of sides.
- **Change of sides** after three outs: A (sfx 0x3F) swaps the batting side
  (`baseball_change_sides` 0x076400). After the top half of the last inning the game ends at once
  if the side that bats second is ahead; after a full last inning a **tie plays on** (extra
  innings), otherwise the game ends in state 0x14 or 0x15 (`baseball_enter_game_won` 0x07550A /
  `baseball_enter_game_lost` 0x075535; which is the win is *inferred* from the run comparison).
- **Batting types.** Up/Down choose among three types, or four when [0x1880] is set: the fourth,
  MAGIC, depends on that flag (`baseball_select_batting_type` 0x075C76). [0x1880] is set at the
  start of a game (`baseball_main` 0x065686) and cleared when a MAGIC hit is used
  (`baseball_hit_ball` 0x03592C, at 0x03597C); other writers were not followed *(code, tenth
  pass)*.
- **Swing.** A gives a swing value of 1 (40 in 100) or 2 at random, with a timing value set by the
  difficulty [0x1858] (`baseball_read_swing_key` 0x06579B).

### Calls, hits and outs *(code, bank 0, tenth pass)*

- **Strike zone** (`baseball_judge_pitch` 0x038C0D): when the pitch passes the batter it is a
  strike if the ball's screen position is inside the zone (batting view: x 0x80–0xBF and y greater
  than 0x92, i.e. low on the screen; pitching view: x 0x8D–0xB3, y greater than 0x64) or the batter
  swung. Outside the zone without a swing it is a ball, but only in the batting view, so no balls
  are called while the player pitches.
- **The computer at bat** (`baseball_pitch_release` 0x035094, `baseball_cpu_take_strike`
  0x064C5E): it swings on time when rand(100) is below 75 (EASY) or 85 (MEDIUM, HARD), takes a
  called strike below 85 / 90, and otherwise swings late. With no balls called, the computer's
  batters are never walked *(inferred from the code)*.
- **Calls.** Strike, ball, foul, walk ("ball four") and home run each slide in a banner (sprite
  0x84B; `baseball_draw_pitch_banner` 0x0751E9 in the batting and pitching views,
  `baseball_draw_field_banner` 0x0752DD in the field view). A third strike shows the strike-out
  frame and the batter fades out (`baseball_draw_batting_view` 0x0385B6).
- **Foul** (`baseball_call_foul` 0x074FEA): a ball landing outside the lines in the field view
  sends the runners back (`baseball_runners_return` 0x065064) and adds a strike unless there are
  already two.
- **Walk** (`baseball_pitch_banner_done` 0x038B90): after the fourth ball the walk banner, and
  the forced runners move up (`baseball_walk_advance` 0x038B84).
- **Home run**: a ball that flies past the home-run distance before bouncing
  (`baseball_ball_update` 0x038D0B) brings the HOME banner (`baseball_start_home_run_banner`
  0x07504E) and every runner comes home (`baseball_home_run_runners` 0x038A67). The home-run hit
  result is only possible after five hits since the last home run, and for the player only with
  the POWER batting type (`baseball_pick_hit_result` 0x035503).
- **Hit direction** (`baseball_hit_ball` 0x03592C): when the player bats, Left or Right held as
  the bat meets the ball picks the side of the field (the sign of the ball's x speed), else the
  side is random. *(observed)* At the first hit (frame 429) of three `-c 11` runs with A every
  30 frames, the x speed [0x180D] was 0xF9FE (negative) with Left held and 0x0625 with Right held
  or no direction.
- **Pitching** (`baseball_pitch_release` 0x035094): when the player pitches, Left or Right held
  moves the aim to that side (otherwise one pitch in ten goes to the other side) and sets the
  direction of the curving pitch type's curve.
- **Field view** (`baseball_field_input` 0x0655E6): when the player's side bats, A sends the
  runners on to the next base and B sends them back; when the player fields, A makes the fielder
  holding the ball play it (a throw to the base the lead runner heads for, or to the pitcher when
  nobody runs) and B makes him chase the nearest runner or walk back to the mound. *(observed)* In
  two `-c 11` runs with Right held and A every 30 frames, the runner on first ran for second and
  was tagged out (second out at frame 2 865); with B pressed between the A presses he stayed on
  first and no second out came. The fielding side's B was not tried in the emulator.
- **Outs**: fly-outs (caught before the first bounce, `baseball_fly_out_check` 0x033D8C),
  force-outs at a base (`baseball_force_out` 0x096BED) and tag-outs between bases
  (`baseball_tag_out_check` 0x096CE9); `baseball_record_out` (0x096B99) counts them in [0x1872],
  and the third ends the half inning.
- **Runs**: a runner completing the leg from third to home adds a run to the batting side and to
  the per-inning table at 0x18A3 / 0x18D4 for the inning scoreboard, with sfx 0x3D and 0x71
  (`baseball_runner_reached_base` 0x0368FA).
- **HUD**: dots on the base diamond of the count panel show the runners
  (`baseball_draw_runner_dots` 0x075560); four corner brackets mark the strike zone
  (`baseball_draw_strike_zone` 0x075737); a yellow star marker shows where a batted ball will
  land (`baseball_draw_landing_marker` 0x0765F9) *(code; the brackets and the star are visible in
  the emulator frames)*.

### Fielding *(code, bank 0, eleventh pass)*

- **Running speeds by side.** Computer fielders, computer runners, the player's fielders and the
  player's runners each use their own speed table, and the difficulty [0x1858] speeds up the
  player's fielders (value 1 adds a quarter, 2 more) (`baseball_run_speed_class` 0x030841, used by
  `baseball_player_run_to`) *(code; which side is which seen in RAM dumps: record +0x2B = 1 marks
  the computer's side)*.
- **Covering a base.** Second base is covered by player 2, or by player 7 when player 2 is the one
  playing the ball; first and third base by the pitcher 8, or by the baseman when the pitcher is
  playing the ball (`baseball_cover_fielder_for_base` 0x063C0E). That player 2 is the second
  baseman and 7 the shortstop is *inferred*.
- **After a throw** a fielder goes back to his post, or backs up the base beyond its cover point
  when someone else covers it (`baseball_fielder_after_throw` 0x036324,
  `baseball_fielder_back_up_base` 0x035F86; "back up" *inferred* from the callers).
- **Relay throws.** Every throw goes through `baseball_pick_relay_receiver` (0x03334E): short
  throws, and throws from fielders 4–6 to 2 or 7, go straight to the receiver; a longer throw goes
  to the player nearest its middle (`baseball_nearest_fielder_to_point` 0x0330C1) unless that is
  the thrower or the receiver *(code)*. The eleventh naming pass took this for code that never
  triggers at the field scale seen ([0x183D] = 0x13), but it does: in a 9 000-frame `-c 11` run
  with A every 25 frames, a break on the relay branch (0x0335F2) stopped at frame 6 652, where a
  throw from player 6 meant for player 3 was given to player 2 instead, and the ball was thrown to
  him ([0x187C] = 2, written at 0x033670 in `baseball_throw_ball`, frame 6 667) *(observed with
  `MYAC_BREAK_PC`, `MYAC_RAMDUMP` and `MYAC_WATCH=187C`)*. So it is live, not unused content.

## Controls

| Button | Action |
|--------|--------|
| Up / Down | choose the batting type; the list wraps (Up from POWER goes to MAGIC) *(observed)* |
| A | confirm the batting type, then swing *(observed that A starts the pitch and that the batter swings on later presses; the exact timing was not studied)*. In the field view: runners on (batting) or the fielder plays the ball (fielding) *(code)* |
| Left / Right | held when the bat meets the ball: hit to that side *(observed through the ball's x speed; see Calls, hits and outs)*; when pitching: aim and curve direction *(code)*. Earlier short tests saw no effect because they never hit the ball |
| B | field view: runners back to their bases (batting) *(observed)*, or the fielder chases a runner or walks back (fielding) *(code)*; no effect in the batting view *(observed, short tests)* |

## Settings screen

Title "BASEBALL SETTINGS", two pages *(observed)*:

1. **CHOOSE COURTS** (sic; the pictures are ballparks): Right cycles FARM → STADIUM → PARK → FARM.
   **CHOOSE INNINGS**: 3 → 6 → 9. A goes to page 2.
2. **CHOOSE TEAM**: a round team badge with a character and name (Jack first, then Emily, …).
   **CHOOSE DIFFICULTY**: EASY → MEDIUM → HARD. A starts the game.

The heading "CHOOSE COURTS" is the same text as on the Tennis settings screen, apparently reused
*(inferred)*. Effects of these choices in play were not checked, except that "INNINGS 1/9"
appeared after 9 innings was chosen.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x09B591 when the
game is launched; the game reads RAM 0x0001 at 0x062C6A (same marker scheme as Tennis).

## Screens and modes

Settings (2 pages) → batting screen *(observed)*. A change of sides and fielding were reached in
the eighth pass's long run *(observed)*; the game end was not.

## Graphics

*(observed)* A pseudo-3D field drawn as background layers (sky, trees, a farmhouse for FARM,
infield and plate), a large batter sprite seen from behind, a small pitcher and fielders, and the
HUD panels described above.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 11`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 230 distinct sprite images (2-bpp 68, 4-bpp 61,
6-bpp 101; most common sizes 16×16 (28), 32×32 (24), 64×16 (23)), 2 layer images and no
meta-sprites. The run starts the game directly, so it covers only the screens reached with that
input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* The shared bank-0 start jingle (wave 0x0D0DF1, see
Tennis) plays at the start; a longer sample (0x10F521, about 163 frames) recurs 18 times in 45 s,
probably crowd or music *(inferred)*. Other samples start on swings and calls
(0x1031AF, 0x0C1383, 0x10B0FF, 0x105901 and more).

## Unused content

None found yet. Checked: all court, innings, team and difficulty values are selectable. Noted
oddity, not unused content: the "CHOOSE COURTS" heading on a baseball screen.

## Notes for ports

- Logic at 30 Hz (wait argument 2).
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378.
- **Emulator caution (fixed):** an idle run of this game (`myac220emu ROM -c 11 -f 5400`) used to
  print stray "rwatch" lines at frame 5342 and then crash with a segmentation fault. The cause was
  in the emulator front end, not the game: `hist_pos` in `src/main_emu.c` was a signed `int` that
  overflows after 2^31 instructions, and the negative index then overwrites the `xtrace` pointer
  next to the history buffer (seen in gdb: `fprintf` called with a PC value as the stream). Any
  game hits this after enough frames; Baseball's idle loop just gets there first. Since fixed:
  `hist_pos` is now unsigned, and the same idle run (`-c 11 -f 5600`) finishes without stray
  lines or a crash *(observed, tenth pass)*.

### Code map

*(code, bank 0)* The settings screen is one copy of the common settings template (state [0x1600]:
0 enter page, 1 page shown, 0xA back to the menu, 0xB start the game; values from 0x1602); the game
side has few named routines yet.

| Routine or RAM | Address | Role |
|---|---|---|
| `baseball_settings` | 0x09AC8B | settings screen (catalog 111): A/B page forward/back, Up/Down row, Left/Right value |
| `baseball_settings_write_handoff` | 0x09B57D | writes 0x03E7, 0x0378 and the chosen values to RAM 0x0000.. |
| `baseball_main` | 0x065686 | per-frame game handler (screen 11) |
| `baseball_init` | 0x062D30 | first-frame set-up |
| `baseball_enter_batting` / `baseball_enter_pitching` / `baseball_enter_field_view` | 0x0638B3 / 0x0639D2 / 0x064900 | states 0, 7 and 4: the three views |
| `baseball_select_batting_type` / `baseball_select_pitch_type` | 0x075C76 / 0x075EDC | states −1 / −7 |
| `baseball_read_swing_key` | 0x06579B | A: swing value 1 or 2 with a timing by difficulty |
| `baseball_change_sides` | 0x076400 | state 0x16: sides, innings, extra innings, game end |
| `baseball_pitch_release` | 0x035094 | pitch type, aim and curve; the computer batter's swing or take |
| `baseball_judge_pitch` | 0x038C0D | strike or ball by the strike zone and the swing |
| `baseball_hit_ball` / `baseball_pick_hit_result` | 0x03592C / 0x035503 | bat meets ball: result, speed, side (Left/Right); home run only after five hits |
| `baseball_field_input` | 0x0655E6 | field view A/B for either side |
| `baseball_call_foul` / `baseball_pitch_banner_done` | 0x074FEA / 0x038B90 | foul; after a strike or ball, strike-out and walk |
| `baseball_start_home_run_banner` / `baseball_home_run_runners` | 0x07504E / 0x038A67 | HOME banner / every runner home |
| `baseball_fly_out_check` / `baseball_force_out` / `baseball_tag_out_check` / `baseball_record_out` | 0x033D8C / 0x096BED / 0x096CE9 / 0x096B99 | the three kinds of out; out count |
| `baseball_runner_reached_base` | 0x0368FA | runs, per-inning table, next batter |
| `baseball_draw_pitch_banner` / `baseball_draw_field_banner` | 0x0751E9 / 0x0752DD | call banners (sprite 0x84B) |
| `baseball_draw_runner_dots` / `baseball_draw_strike_zone` / `baseball_draw_landing_marker` | 0x075560 / 0x075737 / 0x0765F9 | HUD runners, strike-zone brackets, landing star |
| `baseball_run_speed_class` | 0x030841 | which of four running-speed tables a player uses |
| `baseball_cover_fielder_for_base` / `baseball_fielder_after_throw` / `baseball_fielder_back_up_base` | 0x063C0E / 0x036324 / 0x035F86 | base cover; after a throw: back to the post or back up a base |
| `baseball_pick_relay_receiver` / `baseball_nearest_fielder_to_point` | 0x03334E / 0x0330C1 | relay: a long throw goes to the player nearest its middle (observed once) |
| [0x183D] / [0x187C] / [0x1858] | RAM | field scale (0x13 seen) / player the ball is thrown to / difficulty |
| `baseball_enter_game_won` / `baseball_enter_game_lost` | 0x07550A / 0x075535 | states 0x14 / 0x15 |
| [0x1830] / [0x1832] | RAM | game state / camera view (0 batter, 1 pitcher, 2 whole field) |
| [0x184C] / [0x184D] / [0x184E] | RAM | runs of the two sides / inning |
| 0x1804–0x1806 / 0x1807, 0x1809, 0x180B | RAM | ball velocity / position (32-bit); [0x180D] a copy of the x speed at the hit |
| [0x1872] / [0x1880] / 0x18A3, 0x18D4 | RAM | outs / MAGIC offered / runs per inning of the two sides |

## Open questions

- What do the four batting types change? Known so far: only POWER can give the player a home
  run *(code)*. (Answered: the player also pitches and fields after each change of sides
  *(observed, code)*; [0x1880] is set at the start of a game and cleared when MAGIC is used
  *(code)*.)
- Does the chosen ballpark change the batting view?
