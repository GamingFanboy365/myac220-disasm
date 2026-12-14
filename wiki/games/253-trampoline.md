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

### Rules

*(code, bank 2, sixth pass)*

- **Bounces.** With the Up arrow shown ([0x1631] = 1) and fewer than 10 bounces so far, Up starts
  a bounce (`trampoline_trick_input` 0x04A832). A routine is **11 bounces** ([0x166B]); after the
  eleventh the round ends (`trampoline_update_gymnast` 0x04B204). This is the fixed length before
  FINISH!.
- **Trick prompts.** For each bounce the game makes a sequence of **3 to 8 buttons** from one of
  six pattern tables by length (`trampoline_make_trick_sequence` 0x04BA42); the length grows with a
  level value (3, 4, 5–6 or 7–8 steps, `trampoline_next_trick` 0x04BD68). In the air each button
  pressed is compared with the next step: right → sfx 0x64 and the step blinks; wrong → sfx 0x65,
  the step shakes and the sequence is marked as having a mistake (`trampoline_trick_input`).
  The buttons are A, B and Up in one control set, another three keys in the second (two players).
- **Rating** at the landing (`trampoline_start_rating` 0x04BDE1): no button entered, all steps
  right, a wrong button, or otherwise each picks its own message sprite (which of BAD / MISS /
  GOOD is which was not checked). The steps entered also set the lift of the next jump by rand
  within 1–8, 8–19 or 20–29 (`trampoline_roll_jump_power` 0x04BEB0; its use as the lift is
  *(inferred)*).
- **Height** [0x160F] in centimetres, 0–999, shown as d.dd m (`trampoline_draw_height` 0x04B951).
- **Score.** At the end of the routine the round's score 0x1608[round] is computed with a divide
  by 1000 and **capped at 300**, shown as **3.00** (`trampoline_update_gymnast`). So the 3.00 seen
  in play is the top score.
- **Results.** After the last player the results board lists four rows: the players' scores and
  **random rival scores** (all different), sorted highest first (`trampoline_build_results`
  0x04BFEF). Rows slide in, blink and show their scores; after the last row's timer the game stops
  the music and exits through catalog + 100, the settings screen
  (`trampoline_result_show_score_exit` 0x04C5A4). 49 particles (confetti, *inferred*) fall once
  the first score shows (`trampoline_init_results_particles` 0x04CAAE).
- **Decoration.** Camera flashes in the crowd, waving banners and two figures on the arena's big
  screen are drawn by their own routines (`trampoline_update_flash` 0x04C80A,
  `trampoline_update_banner_wave` 0x04C84C, `trampoline_move_screen_figures` 0x04C91E); removing
  each routine's drawing hid the star in the stands, the banners and the big-screen figures
  *(observed in the naming pass)*.

## Controls

| Button | Action |
|--------|--------|
| Up | bounce, when the purple arrow is shown at the bed *(observed)* |
| A, B, Up (in the air) | enter the button sequence shown beside the gymnast: each right button blinks, a wrong one shakes *(code, 0x04A832)* |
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

Settings → GO! → routine → FINISH! → SCORE *(observed)* → results board with three or four rows
and the exit to the settings screen *(code)*.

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
| `trampoline_trick_input` | 0x04A832 | Up to bounce; trick buttons in the air |
| `trampoline_update_gymnast` / `trampoline_update_jump` | 0x04B204 / 0x04ADEC | actions, 11 bounces, round score (max 300); flight and camera |
| `trampoline_make_trick_sequence` / `trampoline_next_trick` | 0x04BA42 / 0x04BD68 | 3–8 step prompts |
| `trampoline_start_rating` / `trampoline_draw_rating` | 0x04BDE1 / 0x04BE58 | rating message |
| `trampoline_roll_jump_power` | 0x04BEB0 | next jump's lift from the steps entered |
| `trampoline_draw_height` | 0x04B951 | height d.dd m |
| `trampoline_build_results` / `trampoline_sort_desc` | 0x04BFEF / 0x04C136 | results with random rivals |
| `trampoline_result_show_score_exit` | 0x04C5A4 | exit to catalog + 100 |
| [0x166B] | RAM | bounces so far |
| [0x160F] | RAM | height in cm (0–999) |
| 0x168F / [0x16AF] | RAM | trick prompt steps / their number |
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378; the settings code runs in
  bank 0 before the bank switch, so the block survives the jump (RAM is not cleared across it,
  see [docs/menu.md](../../docs/menu.md)).

## Open questions

- What goes into the round score before the divide by 1000 (height, tricks, ratings)?
- (Answered: a routine is 11 bounces; the score is capped at 3.00; rival scores are random
  *(code)*.)
- Whether the character choice changes anything besides the sprite and
  palette (nothing else found in the named routines *(code)*).
