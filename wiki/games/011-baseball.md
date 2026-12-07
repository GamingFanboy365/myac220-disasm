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
- Only batting was seen in about 45 s of play; whether the player also pitches or fields was not
  reached.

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

Settings (2 pages) → batting screen *(observed)*. Change of sides, fielding, innings end and game
end were not reached.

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

## Open questions

- Does the player ever pitch or field, or is it batting only?
- What do the four batting types change?
- Does the chosen ballpark change the batting view?
