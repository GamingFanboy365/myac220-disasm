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

How the swing timing or direction is decided was not examined.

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
| A | serve (while the ball is bouncing before a serve); swing at an incoming ball *(observed)* |
| Left / Right / Up / Down | no visible effect during a serve wait; effect during rallies not determined *(observed)* |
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
- End of a match, results and return to the menu: not reached yet.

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

## Unused content

None found yet. Checked: all four courts, all set and game counts and all four opponents can be
selected on the settings screen, and the court choice visibly changes the match. Not checked:
whether all court graphics in flash are reachable, and whether the Bound / Speed ratings change
the ball physics.

## Notes for ports

- Settings hand-over: RAM block at 0x0000 with markers 0x03E7 / 0x0378 (see Settings screen).
  A port that starts the game without the settings screen should use the defaults: Clay, 1 set,
  2 games, red-cap opponent, EASY *(observed defaults on the settings screen)*.
- The game logic runs every frame (wait argument 1, see Overview).
- There is no player sprite to draw; the camera is the player.

### Code map

*(code, bank 0)* The settings screen is one copy of the common settings template (state [0x1600]:
0 enter page, 1 page shown, 0xA back to the menu, 0xB start the game; values from 0x1602); the game
side has few named routines yet.

| Routine or RAM | Address | Role |
|---|---|---|
| `tennis_settings` | 0x090E56 | settings screen (catalog 110): A/B page forward/back, Up/Down row, Left/Right value |
| `tennis_settings_write_handoff` | 0x091B94 | writes 0x03E7, 0x0378 and the chosen values to RAM 0x0000.. |
| `tennis_main` | 0x05AC5D | per-frame game handler (screen 10) |
| `tennis_init` | 0x05AD54 | first-frame set-up |
| `tennis_read_handoff` | 0x05ADA0 | settings words 2–6, or defaults |
| `tennis_point_over` / `tennis_state_point_result` | 0x059F1B / 0x059FED | who won the point; score page |
| `tennis_update_score` / `tennis_score_situation` | 0x05C1EB / 0x05C2D1 | deuce, advantage, game, set, match; set/match point |
| [0x1796]/[0x1797], [0x1798]/[0x1799], [0x179A]/[0x179B] | RAM | points, games, sets of the two sides |
| [0x1780] / [0x1781] | RAM | sets setting / games per set |

## Open questions

- How are swing timing and shot direction decided? Does the D-pad aim shots?
- Do the Bound / Speed ratings change ball behaviour?
- What screen follows the end of the match. (Answered: the match ends when one side has won
  (sets + 1) / 2 sets *(code)*.)
