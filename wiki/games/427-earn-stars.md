# Earn Stars (EARN STARS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 427 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → PUZZLE, entry 29 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 427` |

A space puzzle: the player moves a cursor over planets and other pieces in a nebula and presses A
to act on the piece under it; a piece can push or swallow its neighbours, and the level is over
when every piece is dealt with, or failed when two pieces overlap *(code; observed: A on a ringed
planet grew a ring around it and a nearby dark dot vanished for +100)*. The red flaming creatures
that fly across the screen are decoration: they come on random timers, also with no input at all
*(code, observed)*. An earlier version of this article took them for shots launched with A.
Program 0x51 also runs [Button Jumper](424-button-jumper.md),
[Cylinders](429-cylinders.md), [Dudu Rush](426-dudu-rush.md),
[Earth Shaker](428-earth-shaker.md), [Balance Ball](421-balance-ball.md),
[Balloon Archer](422-balloon-archer.md), [Air Defense](420-air-defense.md),
[Bubble Shooter](423-bubble-shooter.md) and [Colorful Box](425-colorful-box.md).

Code entry points *(code, bank 5)*:

- `main` case 427 at 0x08FC0B calls **`earnstars_main` (0x095B54)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08FC14).
- The twin case 527 at 0x08FC19 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.
- `earnstars_main` calls `sound_play_music` (0x08CBF2) at 0x095BF5 *(code)*.

## Gameplay

*(observed)*

- "Level 1" banner over a blue nebula with a moon and small asteroids. HUD: **Level 1** at top
  left, a small number (**0**) at top right (stars earned? *(inferred)*).
- Level 1: two white-and-purple ringed planets, two small green star-shaped creatures, and a
  yellow arrow cursor in the middle.
- The D-pad moves the arrow freely (it slides while held, faster the longer the key is held).
- Red creatures with flame trails fly across the screen in straight lines from the edges. An
  earlier run took them for shots launched with A and saw their paths bend near the planets. A
  1 200-frame run **with no input at all** showed the same creatures, coming in from the right,
  the top and the left and crossing the planets without changing course *(observed, frames
  280–1 160)*. The code starts them on random timers (see Rules), so they are not launched by A.
- With the arrow moved onto the right-hand planet, a first A press drew a pale ring around the
  planet (score still 0); a second A press widened it, a small dark dot just above the planet
  vanished in a burst of yellow stars, and the score went from 0 to **100** *(observed, A at frames
  360 and 500)*.

### Rules

*(code, bank 5)*

- **20 levels** ([0x1602] = level − 1). States [0x1606]: 0 level banner, 1 play, 2 level clear,
  3 failed. Each level's pieces (8 × 7-word records at 0x160D, count from the table at 0xAB31) are
  copied from the table at 0xB0F7 (`earnstars_load_level` 0x078D14), which also stores the score
  at the start of the level in [0x1604] and puts the cursor at (0xA0, 0x78).
- **Cursor:** the D-pad moves it ([0x1607]/[0x1608], x 0–300, y 0–220). The step [0x1609] starts
  at 2 pixels per game frame and grows by 1 every second game frame up to 8; it falls back to 0 when
  no key is held (`earnstars_read_input` 0x0934E3). Observed with Right held: x went 0xA0, 0xA2,
  0xA4, 0xA6, 0xA9, 0xAD, 0xB2, 0xB8, 0xBF, 0xC7, then +8 per game frame *(observed)*.
- **A** (newly pressed) acts on each piece under the cursor (`earnstars_cursor_on_piece`
  0x058655), at most **7 times per piece** (its counter +3 must be 6 or less), and **not on pieces
  of kind 7 or 8** (0x09360B–0x093617). `earnstars_piece_action` (0x058A18) runs the handler of the
  piece's kind 1–4 (sfx 0x2D); then `earnstars_check_overlap` (0x059BF3) tests the piece against
  all the others.
- **Score:** +10 when a piece is done (`earnstars_piece_done` 0x058B8B), +100 when a piece is
  removed, with the rising stars effect at its place (`earnstars_piece_removed` 0x058C02).
- **Fail:** if the touched piece overlaps another, both are marked, sfx 0x2E plays and the state
  is 3; after 120 game frames the score is put back to its value at the level start and the level
  starts again (`earnstars_failed_wait` 0x0790E0). There are no lives.
- **Clear:** `earnstars_check_clear` (0x058A54) ends the level (sfx 0x14, state 2) when no piece
  is left unresolved (flag +2 of 0 or 1); the remaining pieces become kind 9. After 120 game frames
  the next level; after level 20 the game stays on the clear screen and exits to the catalog after
  9 × 40 game frames (`earnstars_level_clear` 0x079057).
- **B** restarts the level: the score goes back to [0x1604] and `earnstars_load_level` runs
  (0x093665).
- **Comets:** two comets at 0x1727 wait off-screen for rand(200) + 50 game frames, then
  `earnstars_launch_comet` (0x079C2A) picks one of 8 edges or corners with rand(8) and a velocity
  from the table at 0xB150 (`earnstars_update_particles` 0x079361). Nothing in the play logic
  tests them *(code; that they are only decoration is inferred from that)*.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the arrow; it speeds up from 2 to 8 pixels per game frame while held *(observed, code)* |
| A | act on the piece under the arrow (at most 7 times per piece) *(code, observed)*. It does **not** launch the red creatures (an earlier reading) |
| B | restart the level with the score it started with *(code, `earnstars_read_input` 0x0934E3 at 0x093665)*; no visible effect was seen at the very start of level 1, where nothing had changed *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Level n → play *(observed)* → level clear → next level, or failed → the same level; after level 20 the exit *(code)*. Level end and later levels were not reached in the emulator.

## Graphics

*(observed)* A photo-like deep-space background; glossy ringed planets; small animated star and
comet creatures with bright flame trails; a yellow italic HUD font.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 108–136 sample starts per 300 frames, 28
distinct waves (the most of the PUZZLE games); none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*.

### Code map

*(code, bank 5)* One small frame-loop engine shared with the other games of this group (Polar Bear,
Icecream, Happy Smile, Funny Face, Earn Stars): on entry the game RAM 0x1600.. (0x17F words) is
cleared and the random generator seeded from the frame counter [0x2044]; then every frame the
screen set-up (only while [0x1600] is 0), input, update and drawing run.

| Routine or RAM | Address | Role |
|---|---|---|
| `earnstars_main` | 0x095B54 | per-frame handler |
| `earnstars_init` | 0x095B7D | RAM clear, srand, music 5 |
| `earnstars_screen_setup` | 0x093456 | palette, TEXT layer 0 map, start-up routines, fade-in |
| `earnstars_read_input` | 0x0934E3 | reads the D-pad, A and B |
| `earnstars_update` | 0x093695 | game logic step: switch on the state (banner wait, pieces, particles, bonus effects, clear, failed) |
| `earnstars_draw` | 0x0934A5 | sprite drawing |
| [0x1600] | RAM | frame counter (0 = set up the screen) |
| `earnstars_load_level` | 0x078D14 | level pieces from table 0xB0F7, cursor to the centre |
| `earnstars_cursor_on_piece` | 0x058655 | cursor on a piece test |
| `earnstars_piece_action` | 0x058A18 | handler by piece kind 1–4 |
| `earnstars_check_overlap` | 0x059BF3 | overlap → failed |
| `earnstars_check_clear` | 0x058A54 | nothing left → level clear |
| `earnstars_piece_done` / `earnstars_piece_removed` | 0x058B8B / 0x058C02 | +10 / +100 |
| `earnstars_level_clear` | 0x079057 | state 2: next level or exit after level 20 |
| `earnstars_failed_wait` | 0x0790E0 | state 3: restart the level after 120 frames |
| `earnstars_update_particles` | 0x079361 | star particles and the two comets |
| `earnstars_launch_comet` | 0x079C2A | comet from one of 8 edges |
| [0x1602] | RAM | level − 1 |
| [0x1603] / [0x1604] | RAM | score / score at the level start |
| [0x1606] | RAM | state |
| [0x1607] / [0x1608] / [0x1609] | RAM | cursor x / y / speed |
| 0x160D | RAM | pieces (8 × 7 words) |

## Open questions

- What each piece kind (1–4, 7, 8) does when acted on, and which pieces must be removed to clear
  a level. (Answered: the red creatures are decorative comets, not shots; A acts on pieces up to 7
  times each.)
