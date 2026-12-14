# Tennis

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 10 |
| Program ID | 0x02 |
| Flash bank | 0 (the menu bank) |
| Menu path | Main menu carousel, entry 1 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 110 (program 0x01, the menu) |
| Start the game directly | `myac220emu ROM -c 10` (default settings, no settings screen) |
| Start at the settings screen | `myac220emu ROM -c 110` |

A first-person tennis match against one computer opponent. Program 0x02 also holds Golf, Shudu
and Move Box ([docs/game-list.md](../../docs/game-list.md)).

Code entry points *(code, bank 0)*:

- Bank 0's main loop reads the catalog number through the getter at 0x0A6919 and jumps through
  the table at CPU 0x8194 (`0x0A1593`–`0x0A15A1`). Slot 10 lands on 0x0A161C, which calls
  **0x05AC5D** (the Tennis per-frame routine) and then 0x0A6E50 with argument 1. Watching reads of
  the catalog word shows the routine runs once per frame (384 reads in 400 frames) *(observed)*.
- Slot 110 lands on 0x0A162D, which calls **0x090E56** (the settings screen).

## Gameplay

*(observed)* A one-set (by default) match. The camera sits on the near baseline and turns and
tilts to follow the ball, like a first-person view; the player's own character is never drawn.
The harvest of drawn sprites contains only the opponent's front-facing frames, the ball, its
shadow and text, so this is not a missing sprite *(observed with `-H`)*.

- The opponent stands at the far baseline and moves left and right.
- Messages: "Final Set", "1st Serve", "2nd Serve", "Fault", "Net", and a score such as "0-15".
- A small animated "1P" badge flies across the bottom-left corner when a point starts.
- When the player serves, the view moves to the server's side and the ball keeps bouncing in front
  of the camera until A is pressed. With no press the game eventually calls "Fault".
- Rallies happen: in one run, A at frame 600 served, the opponent returned, the view swung back
  and further A presses returned the ball.

### Shots and the opponent

*(code, bank 0, sixth pass)*

- **Swing timing.** A counts only while the ball is falling ([0x174C] < 0) and near enough
  ([0x1752] ≤ 0x111C0); repeated presses are counted in [0x180A]/[0x180B]
  (`tennis_player_try_swing` 0x03FB78). The shot is then launched by `tennis_player_hit`
  (0x03F9FB), with a swing sound 0x26–0x2B by shot type.
- **Direction.** `tennis_choose_aim` (0x03FD58) sets the aim [0x180C] to 1 while Left is held and
  2 while Right is held. With neither, it picks 1 or 2 at 10 % each and 0 (straight) otherwise,
  so 80 % of unaimed shots go straight. That aim 1 sends the ball to the left is *(inferred)*.
- **Serving.** On the player's serve, A (pressed or held) starts the serve, the ball is tossed,
  and A while the ball is up hits it with the same aim rule (`tennis_player_serve` 0x0A2871). The
  computer waits 150 frames before its serve, playing the bounce sound 0x1E every 30 frames, and
  tosses at frame 8 of its serve animation (`tennis_opp_serve` 0x0A28D3).
- **Serve side.** After every point `tennis_toggle_serve_side` (0x059FB3) flips the court-side
  words [0x17FD] and [0x1828]; that this makes the serve alternate sides is *(inferred)*. After
  each game the server [0x1792] changes (`tennis_state_game_screen` 0x05AFE1).
- **Faults.** The point message (`tennis_point_message` 0x05A9CA) for reason 3, a first-serve
  fault, goes back to the point set-up instead of the scoreboard, so the server serves again
  (second serve). The net (`tennis_ball_net_check` 0x08139D, sfx 0x36) and the bounce code
  (`tennis_ball_bounce` 0x081247) call the point-over routine with the other reasons.
- **Opponent.** After the player's shot the opponent predicts the ball, runs toward it and swings
  after a set number of frames (`tennis_opp_plan_return` 0x03EF43). At the end of an animation in
  a rally it may move to a random spot soon: with rand(100) below **40, 60 or 80** for EASY,
  MEDIUM and HARD (`tennis_opp_roll_reposition` 0x03ECBC). Its shot type [0x1835]–[0x1837] is
  chosen from rand(100) by game state and difficulty (`tennis_opp_choose_shot` 0x03FD9C; what the
  values mean is *(inferred)*).
- **Shot maths** *(seventh pass)*. Ball positions and speeds are 32-bit, in 1/128 pixel. A player
  shot uses gravity 0x28 (`tennis_player_shot_params` 0x080000). Its depth speed is solved so that
  the ball clears the net (at depth 0x15AC0) at the chosen clearance and lands at the target
  depth, then capped at 0x1194 (`tennis_player_shot_depth` 0x080AC4,
  `tennis_solve_net_clearing_speed` 0x059D7E). The vertical launch speed is solved so the ball
  lands just when it reaches that depth: (target − start) / frames − gravity × frames / 2
  (`tennis_solve_launch_speed` 0x080840). The opponent predicts the landing point by stepping a
  copy of the ball (`tennis_opp_predict_ball` 0x03ED35).
- **Courts.** Two routines scale a 32-bit ball speed by a percentage chosen by the court
  [0x177C] (`tennis_court_factor_a` 0x0814E7, switch table 0xB7FB, and `tennis_court_factor_b`
  0x081617, table 0xB7FF); the bounce code calls them. So the court does change the ball's
  behaviour. Which of the two applies the "Bound" and which the "Speed" rating was not checked.

### Scoring

*(code, bank 0, fourth pass; `tennis_update_score` 0x05C1EB)*

- **Points** run 0, 15, 30, 40 (names from the table at 0xB85E). With both sides on 3 points or
  more and level the call is **deuce**; one ahead is **advantage** to that side; two ahead wins the
  game.
- **A set** is won by the first side to reach the CHOOSE GAMES value ([0x1781], 2/4/6) in games.
  The check compares the games with that value only, so no two-game margin was seen *(code)*.
- **The match** is won by the first side to win (sets + 1) / 2 sets, with the sets value
  [0x1780] from CHOOSE SETS (1, 3 or 5): one set, best of three or best of five.
- The scoreboard page after each point (`tennis_state_point_result` 0x059FED) also marks set point
  and match point (`tennis_score_situation` 0x05C2D1).
- Settings hand-over (`tennis_read_handoff` 0x05ADA0): words 2–6 go to [0x177C] court, [0x1780]
  sets, [0x1781] games, [0x177D] and [0x177F]; without the markers the defaults are 0, 1, 2, 0, 2.

## Controls

| Button | Action |
|--------|--------|
| A | serve (while the ball is bouncing before a serve); swing at an incoming ball *(observed)*. A swing counts only while the ball is falling and near *(code)* |
| Left / Right | held as A hits the ball: aim the shot to one side; otherwise the shot is random, mostly straight *(code, `tennis_choose_aim` 0x03FD58)*. No visible effect during a serve wait *(observed)* |
| Up / Down | no visible effect during a serve wait *(observed)*; not read by the swing code *(code)* |
| B | no visible effect in play *(observed)* |

On the settings screen: D-pad selects and changes options, A = OK, B = BACK (printed at the
bottom of the screen) *(observed)*.

## Settings screen

Title "TENNIS SETTINGS", two pages *(observed)*:

1. **CHOOSE COURTS**: a court picture with "Bound" and "Speed" ratings (green balls). Right cycles
   Clay → Hard → Carpet → Grass → Clay. Ratings shown: Clay bound 2 / speed 2, Hard 4 / 3,
   Carpet 3 / 4, Grass 2 / 3. **CHOOSE SETS** 1 → 3 → 5. **CHOOSE GAMES** 2 → 4 → 6.
   A goes to page 2.
2. **CHOOSE OPPONENTS**: one of four characters with Power / Speed / Skill stars (red cap 4/3/4 is
   the default; also a blue-helmet, a green/pink and an orange character). **CHOOSE DIFFICULTY**
   EASY → MEDIUM → HARD. A starts the match.

Effects checked: the Hard court gives a city background with a grey court in the match, the
default Clay court a sandy court with a village *(observed)*. "Final Set" was shown for the
default one-set match. Sets, games, opponent and difficulty were not checked in play.

How the choice reaches the game *(code, bank 0)*: the settings code at 0x091B94 writes a block to
RAM 0x0000–0x0006: 0x03E7, 0x0378, then the five settings from 0x1602–0x1606 (court first).
At start the game checks the two marker words (0x05ADAB and 0x05ADB5) and copies the values to
0x177C (court), 0x1780, 0x1781, 0x177D and one more word; without the markers it keeps its
defaults (branch to 0x05ADE4). The markers are absent with `-c 10`, which is why that start uses
defaults *(inferred from the same code)*.

## Screens and modes

- Settings page 1 → settings page 2 → match *(observed)*.
- In-match messages listed under Gameplay.
- After each point a scoreboard page; after a game the game screen (A goes on, sfx 1) *(code)*.
- End of a match: `tennis_state_exit` (0x05B05C) calls `exit_to_catalog` with catalog + 100, so
  the match returns to the Tennis settings screen (catalog 110), not to the menu *(code; not
  reached in the emulator)*.

The game state [0x1777] is 0x64 metasprites, 0x65 new set, 0x66 new game, 0x67 new point, 4
point set-up, 5 serve, 0x0A/0x0B/0x0D rally, scoreboard and point message, 0xC9–0xCC point,
game, set and match end *(code, sixth pass)*.

## Graphics

*(observed)* Full-screen court backgrounds on the text layers with a horizon scene (village with
trees for Clay, a city skyline for Hard), a net with posts, and sprites for the opponent, ball,
ball shadow, the "1P" badge and the message text. The view tilts between a high and a low angle
during rallies.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 10`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 193 distinct sprite images (2-bpp 10, 4-bpp 92,
6-bpp 91; most common sizes 16×16 (36), 64×32 (17), 32×32 (16)), 6 layer images and 18 meta-sprites.
The run starts the game directly, so it covers only the screens reached with that input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)*

- A jingle of about 4 s at the start (SPU wave start 0x0D0DF1 on channel 4, frames 21–277). The
  same wave also starts first in Baseball, Table Tennis and Bowling, so it looks like a shared
  start jingle for bank-0 sports games.
- Short samples at frames 271 and 301 (waves 0x0BFB75, 0x0C0D2D), when "Final Set" and
  "1st Serve" appear.
- A ball-bounce sample (wave 0x0C3FEB) about every 44 frames while the ball bounces before a serve,
  and another sample (0x0CCAB5) once the serve is under way; which event it belongs to was not
  pinned down.
- No background music during play: the recorded level drops to silence between effects.
- *(code)* Bounce sounds 0x1F–0x21, net 0x36, swing sounds 0x26–0x2B, point messages 0x34/0x35
  and crowd 0x3B/0x3C (at frame 50 of the message). Each opponent also has its own sound when it
  hits, from the table at 0xB840 by opponent [0x177D] (`tennis_opp_hit` 0x03FAC2).

## Unused content

One code-only find (below). Checked: all four courts, all set and game counts and all four opponents can be
selected on the settings screen, and the court choice visibly changes the match. Not checked:
whether all court graphics in flash are reachable. The court does change the ball physics
through two per-court speed percentages *(code; see Shots and the opponent)*.

- **A key-0x0A log nobody reads** *(code, tenth pass)*: every frame `tennis_main` calls
  `tennis_log_key0a_states` (0x05ABDA), which records the state of input key index 0x0A for
  three frames after it is first non-zero (0x17E3–0x17E5, index [0x17E6]) and then clears them.
  Nothing else reads those words. *(observed)* In a 3 000-frame `-c 10` run with A every 40
  frames, the only reads of 0x17E3–0x17E6 were of the index, by the routine itself (0x05ABE7,
  0x05AC22). Key 0x0A is the same unidentified key that Golf's swing and Darts count; no known
  button sets it. See
  [Games: unused content](../unused-content-games.md#tennis-a-key-0x0a-log-nobody-reads-bank-0).

## Notes for ports

- Settings hand-over: RAM block at 0x0000 with markers 0x03E7 / 0x0378 (see Settings screen).
  A port that starts the game without the settings screen should use the defaults: Clay, 1 set,
  2 games, red-cap opponent, EASY *(observed defaults on the settings screen)*.
- The game logic runs every frame (wait argument 1, see Overview).
- There is no player sprite to draw; the camera is the player.

### Code map

*(code, bank 0)* The settings screen is one copy of the common settings template (state [0x1600]:
0 enter page, 1 page shown, 0xA back to the menu, 0xB start the game; values from 0x1602). The
ball (0x1748–0x1759) and the opponent (0x1813–0x1824) are 32-bit velocity and position triples.

| Routine or RAM | Address | Role |
|---|---|---|
| `tennis_settings` | 0x090E56 | settings screen (catalog 110): A/B page forward/back, Up/Down row, Left/Right value |
| `tennis_settings_write_handoff` | 0x091B94 | writes 0x03E7, 0x0378 and the chosen values to RAM 0x0000.. |
| `tennis_main` | 0x05AC5D | per-frame game handler (screen 10) |
| `tennis_log_key0a_states` | 0x05ABDA | logs key 0x0A for three frames into 0x17E3–0x17E5; never read |
| `tennis_init` | 0x05AD54 | first-frame set-up |
| `tennis_read_handoff` | 0x05ADA0 | settings words 2–6, or defaults |
| `tennis_point_over` / `tennis_state_point_result` | 0x059F1B / 0x059FED | who won the point; score page |
| `tennis_update_score` / `tennis_score_situation` | 0x05C1EB / 0x05C2D1 | deuce, advantage, game, set, match; set/match point |
| `tennis_state_new_point` / `tennis_state_setup_point` | 0x05AF95 / 0x05B06E | states 0x67 and 4: point set-up, court load (`tennis_load_court` 0x05B124) |
| `tennis_state_serve` / `tennis_player_serve` / `tennis_opp_serve` | 0x0A285B / 0x0A2871 / 0x0A28D3 | state 5: the serve, by server [0x1792] |
| `tennis_toss_ball` / `tennis_begin_serve` / `tennis_place_server` | 0x0A2C36 / 0x0A2BD7 / 0x0A2B53 | serve sub-states [0x1791] |
| `tennis_serve_announcements` | 0x05A272 | "Final Set", set/match point, advantage, 1st/2nd serve messages |
| `tennis_player_try_swing` / `tennis_choose_aim` / `tennis_player_hit` | 0x03FB78 / 0x03FD58 / 0x03F9FB | the player's swing, aim and shot |
| `tennis_ball_bounce` / `tennis_ball_net_check` | 0x081247 / 0x08139D | bounces, out, net |
| `tennis_court_factor_a` / `_b` | 0x0814E7 / 0x081617 | per-court speed percentages |
| `tennis_point_message` | 0x05A9CA | message by point reason [0x1795]; reason 3 re-serves |
| `tennis_toggle_serve_side` / `tennis_reset_serve_side` | 0x059FB3 / 0x059FE0 | court side after each point / each game |
| `tennis_state_point_done` / `_game_screen` / `_set_done` / `_exit` | 0x05AFA2 / 0x05AFE1 / 0x05B03D / 0x05B05C | states 0xC9–0xCC |
| `tennis_opp_plan_return` / `tennis_opp_move_to` | 0x03EF43 / 0x03F04D | the opponent's run to the ball |
| `tennis_opp_choose_shot` / `tennis_opp_hit` | 0x03FD9C / 0x03FAC2 | its shot and per-opponent sound |
| `tennis_opp_roll_reposition` / `tennis_opp_reposition` | 0x03ECBC / 0x059C17 | 40/60/80 % chance to move to a random spot |
| `tennis_player_shot_params` / `tennis_player_shot_depth` | 0x080000 / 0x080AC4 | shot type, gravity 0x28 / depth speed over the net, cap 0x1194 |
| `tennis_solve_net_clearing_speed` / `tennis_solve_launch_speed` | 0x059D7E / 0x080840 | depth speed that clears the net / vertical launch speed |
| `tennis_opp_predict_ball` | 0x03ED35 | opponent steps a copy of the ball to its depth |
| `tennis_opp_set_anim` / `tennis_opp_animate` / `tennis_opp_anim_done` | 0x03EAB1 / 0x03EB55 / 0x03EAEA | opponent animation [0x1832] |
| `tennis_draw_ball` / `tennis_opp_update` / `tennis_sort_sprites` | 0x05BD84 / 0x05C014 / 0x05BA06 | projection with the camera and draw order |
| [0x1777] | RAM | game state |
| [0x1791] / [0x1792] / [0x1793] | RAM | serve sub-state / server / last hitter |
| [0x177C] / [0x177D] / [0x177F] | RAM | court / opponent / difficulty |
| [0x180C] | RAM | aim of the player's shot (0 straight, 1, 2) |
| [0x1796]/[0x1797], [0x1798]/[0x1799], [0x179A]/[0x179B] | RAM | points, games, sets of the two sides |
| [0x1780] / [0x1781] | RAM | sets setting / games per set |

## Open questions

- Which court percentage is the "Bound" rating and which the "Speed" rating, and does the aim
  value 1 send the ball left? Not checked in the emulator.
- (Answered: A counts only while the ball is falling and near; Left/Right held at the hit aim the
  shot, otherwise it is mostly straight; the court changes the ball speed by percentages; the
  match ends when one side has won (sets + 1) / 2 sets and returns to the settings screen,
  catalog 110 *(code)*.)
