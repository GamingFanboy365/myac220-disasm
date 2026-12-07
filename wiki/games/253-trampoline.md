# Trampoline

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 253 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Main menu carousel, entry 9 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 353 (program 0x01, the menu, in bank 0) |
| Start the game directly | `myac220emu ROM -c 253` |
| Start at the settings screen | `myac220emu ROM -c 353` |

A trampoline routine: bounce higher with timed Up presses and enter button sequences in the air.
Program 0x23 also holds Fishing and several Mini Game entries
([docs/game-list.md](../../docs/game-list.md)).

Code entry points *(code, bank 2)*:

- Start-up copies the hand-off catalog word 0x0412 to RAM 0x214F at 0x083EAF.
- The main loop calls the getter 0x085832 at 0x080180, checks the value against 0x16F and jumps
  through the table at CPU 0x8194 (bank 2). Slot 253 lands on 0x0803B0, which calls
  **0x04A5E6** (per-frame routine) and then the frame wait 0x085C3C with argument 1. The getter
  is read 284 times in 300 frames, i.e. every frame *(observed)*.
- The settings screen runs in bank 0: slot 353 → 0x0A1902 → **0x0984A2**.

## Gameplay

*(observed)*

- The gymnast stands on a trampoline in an arena; "GO!" starts the routine. A height readout in
  metres sits at top left ("0.00m", reaching "5.20m" in one run).
- A purple Up arrow appears beside the trampoline bed. Pressing Up as it shows makes the gymnast
  bounce; the camera scrolls up with the jump, to a big screen and banners above the arena.
- While in the air a short column of button icons appears beside the gymnast (for example B, B, Up
  or B, A, A). Entering it seems to perform a trick *(inferred)*.
- Ratings appear in coloured text: "BAD", "MISS", "GOOD" (seen at least "BAD" and "MISS").
- After a fixed time "FINISH!" appears and then **SCORE** with a value (3.00 in one run with
  rough inputs).

## Controls

| Button | Action |
|--------|--------|
| Up | bounce, when the purple arrow is shown at the bed *(observed)* |
| A, B, Up (in the air) | enter the button sequence shown beside the gymnast *(inferred from the prompts; the scripted presses were not timed to them)* |
| Left / Right / Down | no clear effect *(observed)* |

## Settings screen

Title "TRAMPOLINE SETTINGS" *(observed)*: **CHOOSE CHARACTER**, four gymnasts in a row (a fair-haired
boy, a girl with a green cap, a spiky-haired boy and a girl with a coloured cap). The selected
one is drawn larger. A starts the routine. The girl with the coloured cap was the one drawn in
play after that character was chosen *(observed)*. Two of these four figures are also the two characters of
Fishing *(observed)*.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x098EDC (bank 0);
the game reads RAM 0x0001 at 0x04A6C1 (bank 2). Same marker scheme as Tennis.

## Screens and modes

Settings → GO! → routine → FINISH! → SCORE *(observed)*. What follows the score (retry, menu) was
not reached in play.

From the code *(bank 2)*: the game reads the settings block at RAM 0: word 2 is the number of
players (0 = one, 1 = two), word 3 the first character (through table 0xE05F in one-player mode),
word 4 the second; without a block it uses character 3 and one player (`trampoline_read_settings`
0x04A6AC). Each player gets one routine (round [0x1602] 0, then 1 in a two-player game). The score
is shown for 180 frames as d.dd; then, after the last player, state 6 shows a results screen of
four 7-word entries at 0x16B6 (`trampoline_show_score` 0x04AB7E, `trampoline_results` 0x04AAFE).
The state [0x1601] is 0 round set-up, 1 GO!, 2 routine, 4 rating message, 5 score, 6 results.

## Graphics

*(observed)* An indoor arena drawn tall enough to scroll vertically: the trampoline and a red
floor, seating, a video screen and coloured banners with stars, and national flags higher up.
Sprites: the gymnast, the button prompts, the purple Up arrow, rating texts and a blue height
panel.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 253`, A pressed every 40 frames from
frame 200, with short Left, Right and Up holds) recorded 215 distinct sprite images (2-bpp 18, 4-bpp
52, 6-bpp 145; most common sizes 64×8 (88), 64×32 (27), 16×16 (18)), 21 layer images and 19
meta-sprites. The run starts the game directly, so it covers only the screens reached with that
input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Background music throughout (wave 0x11D058, about
188 frames long, restarted 12 times in 40 s), with bounce and prompt effects (0x1213BA, 0x1230E2)
and a longer sample near FINISH! (0x0F8AD0).

## Unused content

None found yet. Checked: all four characters are selectable.

## Notes for ports

- Logic every frame (wait argument 1).
- The character choice selects a palette set from table 0xDDD0 *(code, `trampoline_round_setup`
  0x04A714)*; no other use of it was found in the named routines.
- The rating message (state 4) uses message frame [0x162D]; frame 0 leads to the score (end of the
  routine), frame 3 sets a 30-tick pause and the others 6 ticks *(code, `trampoline_msg_rating`
  0x04AA91; which frame is BAD, MISS or GOOD was not checked)*.

### Code map

*(code; settings in bank 0, game in bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `trampoline_settings` | 0x0984A2 (bank 0) | settings screen (catalog 353) |
| `trampoline_settings_write_handoff` | 0x098EC8 (bank 0) | writes 0x03E7, 0x0378 and the choices to RAM 0 |
| `trampoline_main` | 0x04A5E6 | per-frame handler |
| `trampoline_read_settings` | 0x04A6AC | players and characters from the block |
| `trampoline_round_setup` | 0x04A714 | state 0 |
| `trampoline_play` | 0x04A807 | state 2: jump, tricks, rating, camera |
| `trampoline_msg_rating` / `trampoline_show_score` | 0x04AA91 / 0x04AB7E | states 4 / 5 |
| `trampoline_results` | 0x04AAFE | state 6 |
| [0x1601] | RAM | state |
| [0x1602] | RAM | round (player 0 or 1) |
| [0x1606] / [0x1607] | RAM | characters of player 1 / 2 (−1 = no second player) |
| 0x1608 | RAM | score per round |
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378; the settings code runs in
  bank 0 before the bank switch, so the block survives the jump (RAM is not cleared across it,
  see [docs/menu.md](../../docs/menu.md)).

## Open questions

- How is the score computed (height, tricks, ratings)?
- How long is a routine? Whether the character choice changes anything besides the sprite and
  palette (nothing else found in the named routines *(code)*).
