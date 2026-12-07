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

## Controls

| Button | Action |
|--------|--------|
| A | serve; hit the ball *(observed: A starts play and rallies follow)* |
| D-pad, B | effect not determined; Left held alone does not serve *(observed)* |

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

Settings → match *(observed)*. End of a game or match: not reached.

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

None found yet. Checked: all four opponents, the three "innings" values and three difficulties
are selectable.

**"CHOOSE INNINGS" is the game's own mistake, not an emulator error** *(code and observed)*. The
labels on this screen are sprite graphics, not text, and neither "CHOOSE" nor "INNINGS" exists as
a string in the ROM. The Table Tennis settings draw routine 0x083264 (reached from dispatcher
0x082E44, jump table 0x8F8E on state 0x1600) calls the metasprite routine 0x0895A5 at
0x0834E3–0x0834F4 with group 0x3B, frame 0x0A (+1 when the row is highlighted), at x 0x11,
y 0x9C. That frame is the INNINGS label Baseball also uses. The same label sheet holds SETS and
GAMES (used by Tennis), which would have fit. The 3/5/7 choice reads like a best-of count of games.

## Notes for ports

- Logic at 30 Hz (wait argument 2).
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378.
- The default opponent differs between a start through the settings screen and a direct
  `-c 22` start, so the game's own default is not the settings screen's default.

### Code map

*(code, bank 0)* The settings screen is one copy of the common settings template (state [0x1600]:
0 enter page, 1 page shown, 0xA back to the menu, 0xB start the game; values from 0x1602); the game
side has few named routines yet.

| Routine or RAM | Address | Role |
|---|---|---|
| `tabletennis_settings` | 0x082E44 | settings screen (catalog 122): A/B page forward/back, Up/Down row, Left/Right value |
| `tabletennis_settings_write_handoff` | 0x084143 | writes 0x03E7, 0x0378 and the chosen values to RAM 0x0000.. |
| `tabletennis_main` | 0x08C120 | per-frame game handler (screen 22) |
| `tabletennis_init` | 0x08B3C9 | first-frame set-up |

## Open questions

- **What the "innings" value controls in play.** The label itself is settled (see Unused content).
- How do the D-pad and the timing of A shape a return?
- What ends a game and the match?
