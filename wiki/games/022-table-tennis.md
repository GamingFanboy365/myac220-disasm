# Table Tennis

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 22 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | Main menu carousel, entry 4 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 122 (program 0x01, the menu) |
| Start the game directly | `myac220emu ROM -c 22` |
| Start at the settings screen | `myac220emu ROM -c 122` |

First-person table tennis against one computer opponent.

Code entry points *(code, bank 0)*: dispatch slot 22 → 0x0A177F, which calls **0x08C120**
(per-frame routine) and then the frame wait 0x0A6E50 with argument **2** (192 catalog reads in
400 frames, i.e. every second frame *(observed)*). Settings slot 122 → 0x0A178D → **0x082E44**.

## Gameplay

*(observed)* The table is seen from the player's end; only the opponent is drawn, behind the
net, in front of a crowd. Score box "1P" and "COM" at top left with a small yellow dot beside
the side that serves. "Net" appears on a net ball.

- At the start the dot is on 1P and the game waits: with no input (or with Left held) the score
  stayed 0–0 for 40 s.
- With A pressed every 40 frames, rallies happened and the score reached 1P 1, COM 3 after
  about 34 s.

### Scoring

*(code, bank 0, fourth pass)*

- **A game** is won at **11 points with a 2-point lead** (`tabletennis_check_game_end` 0x08BD0D).
  The serve changes every 2 points, and every point once both sides have 10.
- **The match:** the "innings" setting is the match length. `tabletennis_read_handoff` (0x08B31F)
  turns the value 3, 5 or 7 into **2, 3 or 4 games to win** ([0x16AD]; the 7 case is the fall-through
  at 0x08B393, read here), so the choice is best of 3, 5 or 7 games. Without the settings block
  (a direct `-c 22` start) the value is 5, best of five. Between games A goes on, the other side
  serves first in the next game, and the match ends when either side has the games needed
  (`tabletennis_next_game_input` 0x08C056).
- **Score calls:** after each point the score is called by voice, one sound per number from the
  table at 0xD8E5, the server's score first; ties from 10–10 on use sfx 0x9D
  (`tabletennis_call_score` 0x08DB8F). That the sounds are spoken numbers is *(inferred)* from the
  per-number table.

### Points and states

*(code, bank 0, sixth pass)*

- **Swing button.** A human side swings when its swing button is newly pressed and the ball is
  in reach. `tabletennis_read_swing_button` (0x08BA82) returns 3 for A (key 4) and 0 otherwise; a
  first key read is overwritten, so the codes 1 and 2 that its caller also tests never occur. The
  swing is therefore A alone; the D-pad is not read by the swing code.
- **How a point ends** (`tabletennis_point_over` 0x050EEC, once per point): reason 0 from the net
  check, 1 and 2 from the rally ball code (`tabletennis_ball_update_rally` 0x05129E), 3 from the
  serve ball code (`tabletennis_ball_update_serve` 0x051469). Reasons 0 and 1 give the point to the
  side that did not hit last ([0x16BF]), 2 and 3 to the hitter. Then win and lose poses, the score,
  state 0x0B and sfx 0x35 (reason 0) or 0x7D (reason 1). Which ball event each of 1–3 is was not
  pinned down.
- **States** [0x1657] (switch table 0xD9FA): 0 load, 0x64 game start, 2 serve wait (40 frames),
  4 serve, 5 computer serve, 0x0A rally, 0x0B point result, 0x0C game check, 0x14/0x15 game end
  screen, 0x1A/0x1B match result, 0x65 game won. On the match result A (sfx 0x3F) sets the exit
  catalog.
- **Ball physics** *(seventh pass)*. The serve toss sets gravity 0x22 and an upward speed of
  isqrt(2 × gravity × height to go), so the ball peaks exactly at the side's toss height
  (`tabletennis_serve_toss` 0x051EF9). The serve and returns solve their speeds the same way as
  Tennis: a depth speed that clears the net and a launch speed that lands the ball on time
  (`tabletennis_serve_hit` 0x052445). The view is a perspective projection from an eye point onto
  the screen plane (`tabletennis_project_point` 0x050DC2).
- **Swing reach** *(seventh pass)*. `tabletennis_swing_reach` (0x052052) gives each swing
  animation one of three reaches, 0x0A00, 0x0780 or 0x0500, but its case code tests a local that
  is always 0, so every case returns its first value; the other branches are dead *(code)*.
- **Walls** *(ninth pass)*. Past the side limits (ball x outside ±0x41A0) or the end limits
  (z outside ±0x60E0) the ball bounces back at a quarter of its speed, vx = −vx/4 or vz = −vz/4;
  the limits are the same for one and two players (`tabletennis_ball_wall_bounce` 0x0510F0,
  called from `tabletennis_ball_update_rally`) *(code)*.

### The computer opponent

*(code, bank 0, ninth pass)*

- **Swing timing.** The computer starts its swing so that the hit frame of the chosen swing
  animation meets the ball: it waits the frames until the ball arrives minus the animation's
  frames to the hit (`tabletennis_schedule_swing` 0x052317, `tabletennis_anim_frames_to_hit`
  0x050C04).
- **Shot choice gets harder with long rallies and higher levels**
  (`tabletennis_choose_shot_kind` 0x052628). Until the rally count [0x1656] reaches the level
  [0x165A] + 5 (a value read from the settings hand-off; that it is the difficulty is not
  pinned), special shots are only set or cleared by small chances. After that it picks a
  style (rand(3), or 4 when rand(100) < 4 × level + 12) and special shots with chances that grow
  with the level. `tabletennis_cpu_pick_special_shot` (0x0525F9) picks special shot 1 or 2 at
  50 % each.
- **Special shot 1 is fast and low:** its height offset is −0xC0 and its target x is halfway
  between the ball and the picked x (`tabletennis_set_return_aim` 0x052926). What special shot 2
  does was not followed.

## Controls

| Button | Action |
|--------|--------|
| A | serve; hit the ball *(observed: A starts play and rallies follow)* |
| D-pad, B | not read by the swing code; only A swings *(code, 0x08BA82)*. Left held alone does not serve *(observed)* |

## Settings screen

Title "TABLE TENNIS SETTINGS", one page *(observed)*:

- **CHOOSE OPPONENTS**: Speed / Power / Accuracy stars and a portrait. Right cycles four
  characters: red cap (4/3/4, the default), an orange-haired one in green, one in pink and purple,
  and an orange-haired girl (3/4/5).
- **CHOOSE INNINGS**: 3 → 5 → 7.
- **CHOOSE DIFFICULTY**: EASY → MEDIUM → HARD.
- A starts the match.

The chosen opponent is the one drawn across the table (the girl appeared after that character was chosen)
*(observed)*. With `-c 22` and no settings screen, the opponent drawn was the orange-haired
character in green, not the red-cap default of the settings screen *(observed)*.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x084157; the
game reads RAM 0x0001 at 0x08B334 (same marker scheme as Tennis).

## Screens and modes

Settings → match *(observed)*. End of a game: a game-end screen with the games won (state 0x14,
`tabletennis_game_end_screen` 0x08D458); end of the match: a result screen with sfx 0x9F/0xA0 by
the winner, left with A (`tabletennis_match_result` 0x08D911) *(code; not reached in the
emulator)*.

## Graphics

*(observed)* A full-screen background with a blue table, a net, a chequered floor, banners
reading "TABLE T…" and a dense crowd with balloons; sprites for the opponent, the orange ball and
its shadow, the score box and the "Net" message.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 22`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 194 distinct sprite images (2-bpp 4, 4-bpp 35,
6-bpp 155; most common sizes 32×32 (44), 32×16 (44), 8×32 (18)), 1 layer image and no meta-sprites.
The run starts the game directly, so it covers only the screens reached with that input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* The shared bank-0 start jingle (wave 0x0D0DF1)
for about 4 s, then no music. Hit sounds (wave 0x11B761, 28 times in 40 s; 0x11BEA7) and other
short effects during rallies; longer samples (0x0D6993, 0x0DA0F5) when points end
*(inferred from timing)*.

## Unused content

One piece of dead code (the effect below). Checked: all four opponents, the three "innings"
values and three difficulties are selectable.

**"CHOOSE INNINGS" is the game's own mistake, not an emulator error** *(code and observed)*. The
labels on this screen are sprite graphics, not text, and neither "CHOOSE" nor "INNINGS" exists as
a string in the ROM. The Table Tennis settings draw routine 0x083264 (reached from dispatcher
0x082E44, jump table 0x8F8E on state 0x1600) calls the metasprite routine 0x0895A5 at
0x0834E3–0x0834F4 with group 0x3B, frame 0x0A (+1 when the row is highlighted), at x 0x11,
y 0x9C. That frame is the INNINGS label Baseball also uses. The same label sheet holds SETS and
GAMES (used by Tennis), which would have fit. The 3/5/7 choice is a best-of count of games (see Scoring).

**A celebration effect that never shows** *(code, observed)*. In states 0x64, 0x65 and 0x1B the
game spawns up to three effects (`tabletennis_effects_spawn_timer` 0x08DF4A,
`tabletennis_effects_spawn` 0x08DD12), but `tabletennis_effects_update` (0x08DE87) jumps over its
whole body (0x08DE90–0x08DF46) with its first instruction, so the effects are never stepped or
drawn; its two palette helpers 0x08DE3C/0x08DE59 are reached only from that dead body. A break on
0x08DE90 never stopped in 3 000 frames. With the jump patched to NOPs the body and the helpers run
at the game start, but the screen did not change in frames 0–260. Details in
[unused-content-games.md](../unused-content-games.md#table-tennis-a-celebration-effect-that-jumps-over-itself-bank-0).

## Notes for ports

- Logic at 30 Hz (wait argument 2).
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378.
- The default opponent differs between a start through the settings screen and a direct
  `-c 22` start, so the game's own default is not the settings screen's default.

### Code map

*(code, bank 0)* The settings screen is one copy of the common settings template (state [0x1600]:
0 enter page, 1 page shown, 0xA back to the menu, 0xB start the game; values from 0x1602). The
player records are 0x16ED (side 0) and 0x18EB (side 1); [0x1658] = 0 in one-player games.

| Routine or RAM | Address | Role |
|---|---|---|
| `tabletennis_settings` | 0x082E44 | settings screen (catalog 122): A/B page forward/back, Up/Down row, Left/Right value |
| `tabletennis_settings_write_handoff` | 0x084143 | writes 0x03E7, 0x0378 and the chosen values to RAM 0x0000.. |
| `tabletennis_main` | 0x08C120 | per-frame game handler (screen 22) |
| `tabletennis_init` | 0x08B3C9 | first-frame set-up |
| `tabletennis_read_handoff` | 0x08B31F | settings; innings 3/5/7 → 2/3/4 games to win |
| `tabletennis_check_game_end` | 0x08BD0D | 11 points, 2 clear; serve every 2 points, every point from 10–10 |
| `tabletennis_next_game_input` | 0x08C056 | next game or match end |
| `tabletennis_call_score` | 0x08DB8F | score called by voice (table 0xD8E5) |
| `tabletennis_state_load` / `_game_start` / `_game_won` | 0x08B858 / 0x08B90B / 0x08B953 | states 0, 0x64, 0x65 |
| `tabletennis_state_serve_wait` / `tabletennis_place_for_serve` | 0x08BA4B / 0x08B98F | state 2: players to the serve positions |
| `tabletennis_state_serve` / `tabletennis_state_cpu_serve` | 0x08BB24 / 0x08BBD8 | states 4 / 5 |
| `tabletennis_rally_swings` | 0x08BC68 | state 0x0A: human and computer swings |
| `tabletennis_read_swing_inputs` / `tabletennis_read_swing_button` | 0x08BAC0 / 0x08BA82 | A only |
| `tabletennis_point_over` / `tabletennis_set_point_pose` | 0x050EEC / 0x050D0F | point reasons 0–3, poses |
| `tabletennis_ball_update_rally` / `_serve` / `tabletennis_ball_net_check` | 0x05129E / 0x051469 / 0x050FEE | ball, bounces (sfx 0x8F/0x90), net |
| `tabletennis_update_players` | 0x05362A | one or two players |
| `tabletennis_draw_ball` | 0x0519A5 | the ball and its shadow, in one or two views (formerly listed here as `tabletennis_draw_players`; *observed*: with its call patched out only the ball and shadow, about 85 pixels, disappear) |
| `tabletennis_ball_wall_bounce` | 0x0510F0 | side and end limits, bounce at a quarter speed |
| `tabletennis_schedule_swing` | 0x052317 | computer swing timed to the hit frame |
| `tabletennis_choose_shot_kind` / `tabletennis_cpu_pick_special_shot` / `tabletennis_set_return_aim` | 0x052628 / 0x0525F9 / 0x052926 | computer shot style and special shots / special shot 1 or 2 / return height and target |
| `tabletennis_game_end_screen` / `tabletennis_match_result` | 0x08D458 / 0x08D911 | states 0x14 / 0x1B |
| `tabletennis_effects_spawn_timer` / `_spawn` / `_update` | 0x08DF4A / 0x08DD12 / 0x08DE87 | effects; the updater skips its body (unused) |
| `tabletennis_serve_toss` / `tabletennis_serve_hit` | 0x051EF9 / 0x052445 | toss to a set height (gravity 0x22) / serve speeds |
| `tabletennis_project_point` | 0x050DC2 | perspective projection |
| `tabletennis_swing_reach` | 0x052052 | reach per swing animation; only the first value of each case is used |
| [0x1657] | RAM | game state |
| [0x16BF] | RAM | last hitter |
| [0x169B]/[0x169C] / [0x16AB]/[0x16AC] | RAM | points / games won of the two sides |
| [0x16AD] / [0x168D] | RAM | games to win / server |

## Open questions

- (Answered: the "innings" value 3/5/7 sets the match to best of 3/5/7 games *(code)*; the label
  itself is settled, see Unused content.)
- How does the timing of A shape a return? (The D-pad and B are not read by the swing code;
  only A swings *(code)*.)
- (Answered: games to 11 with a 2-point lead; the match by the games to win *(code)*.)
