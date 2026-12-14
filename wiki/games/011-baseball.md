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
  MAGIC, depends on that flag (`baseball_select_batting_type` 0x075C76). What sets [0x1880] was not
  traced.
- **Swing.** A gives a swing value of 1 (40 in 100) or 2 at random, with a timing value set by the
  difficulty [0x1858] (`baseball_read_swing_key` 0x06579B).

## Controls

| Button | Action |
|--------|--------|
| Up / Down | choose the batting type; the list wraps (Up from POWER goes to MAGIC) *(observed)* |
| A | confirm the batting type, then swing *(observed that A starts the pitch and that the batter swings on later presses; the exact timing was not studied)* |
| Left / Right, B | no visible effect *(observed, short tests)* |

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
- **Emulator caution:** an idle run of this game (`myac220emu ROM -c 11 -f 5400`) prints stray
  "rwatch" lines at frame 5342 and then crashes with a segmentation fault. The cause is in the
  emulator front end, not the game: `hist_pos` in `src/main_emu.c` is a signed `int` that
  overflows after 2^31 instructions, and the negative index then overwrites the `xtrace` pointer
  next to the history buffer (seen in gdb: `fprintf` called with a PC value as the stream). Any
  game hits this after enough frames; Baseball's idle loop just gets there first.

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
| `baseball_enter_game_won` / `baseball_enter_game_lost` | 0x07550A / 0x075535 | states 0x14 / 0x15 |
| [0x1830] / [0x1832] | RAM | game state / camera view (0 batter, 1 pitcher, 2 whole field) |
| [0x184C] / [0x184D] / [0x184E] | RAM | runs of the two sides / inning |

## Open questions

- What sets [0x1880], the flag that offers MAGIC. (Answered: the player also pitches and fields
  after each change of sides *(observed, code)*.)
- What do the four batting types change?
- Does the chosen ballpark change the batting view?
