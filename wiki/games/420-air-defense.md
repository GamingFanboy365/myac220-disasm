# Air Defense (AIR DEFENSE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 420 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → RELAX, entry 19 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 420` |

A ground-cannon shooter: a red gun turret moves along a road at the bottom and fires upward at
red octopus-like creatures dropping from the sky. Program 0x51 also runs
[Bubble Shooter](423-bubble-shooter.md), [Colorful Box](425-colorful-box.md) and Button Jumper,
Earn Stars, Cylinders, Dudu Rush, Earth Shaker, Balance Ball and Balloon Archer.

Code entry points *(code, bank 5)*: case 420 of the program's main switch, at 0x08FB71, calls
**`airdefense_main` (0x09558B)**, then the frame wait with argument 2 (call at 0x08FB7A).

## Gameplay

*(observed)*

- HUD: a row of four red diamonds in a blue frame at top left and **Score 0000** at top right.
  An earlier reading took the diamonds for lives or a shield; they are the **queue of the next
  four shell colours** (below).
- The scene is a dark street at dusk: purple sky, a chain-link fence, a pile of bricks, a
  graveyard silhouette and smoke behind, a road with yellow lane marks at the bottom.
- Red creatures with skull faces float down from the top, some carried by parachute-like
  canopies; small red figures were also seen landing on the road and walking (frames 1 500 and
  2 000), and a red bomb or capsule falling.
- Hits scored about 20 points each (0 → 20 → 40 → 61 → 82 → 103 ...). SCORE reached 182 in
  3 000 frames. *(code, ninth pass)* A hit scores 20 − (enemy y / 32), so an enemy still above
  the top edge (negative y) gives 21 and lower ones fewer (`airdefense_add_score` 0x064F1B, called
  at 0x065C27 and from `airdefense_update_strike` 0x0668EA).
- The four diamonds did not change in 3 000 frames of wave 1.

### Shells, waves and power-ups

*(code, bank 5, ninth pass, unless marked)*

- **The shell-colour queue.** Each time the cannon reloads it takes the next colour from a queue
  of four ([0x1608]–[0x160B]), and a new colour is drawn at random with per-colour weights
  [0x161B]–[0x161E]; the four diamonds (sprite 0x8F) show the queue
  (`airdefense_next_shell_colour` 0x065D39, `airdefense_update_cannon` 0x065541). *(observed)* On
  wave 1 the weights are 4, 0, 0, 0, so every queued colour is 0 and the diamonds stay red. With
  the four weights poked to 0x19 (`MYAC_POKE="161B=19@250-900;161C=19@250-900;161D=19@250-900;161E=19@250-900"`,
  `-c 420`, A tapped every 30 frames from 300), the queue took colours 0–3 and the diamonds showed
  red, blue and cyan.
- **Colours in play:** 1 on wave 1, 2 on waves 2–4, 3 on waves 5–7, 4 from wave 8. Waves 1–16 use
  fixed formations (16 layouts) of up to 30 enemies, 5 columns × 6 rows; later waves get random
  colours (`airdefense_setup_wave` 0x064CA2).
- **The formation** sways left and right between random limits and creeps down at a per-wave
  speed (`airdefense_move_formation` 0x06513D).
- **Capsules** drop from wave 2 on, every few seconds, bouncing between the sides. Caught with the
  cannon they give a power-up: fast shells (5 shots), three shells spreading, a colour-4 shell,
  or a strike that hits every enemy in a column above the cannon (`airdefense_update_capsules`
  0x0662E9, `airdefense_update_cannon` 0x065541, `airdefense_update_strike` 0x066788).
- **The cannon** moves 5 pixels a frame with Left/Right, within x 0x14–0x12C
  (`airdefense_play_input` 0x0650DE, 0x065541).
- A run without any A press (only Right and Left holds) kept SCORE at 0000 for 700 frames, while
  the run whose only input was six A taps at the start had 0040 by frame 500. So A fires, by hand
  *(observed)*.
- "WAVE 01" is shown at the start; later waves were not identified in the dumps. In code the wave
  [0x1602] goes up by one per wave and is kept within **1–99** (`airdefense_next_wave` 0x064FF2).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the turret *(observed)* |
| A | fire *(observed)* |
| B, Up, Down | not read in play (the play input reads A, Left and Right only) *(code, `airdefense_play_input` 0x0650DE)*; on the results panel B leaves the game *(code)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

WAVE 01 → play *(observed)*. No game-over screen was seen in play. From the code *(bank 5)*:

- The state [0x1600] is 0 game set-up, 1 WAVE banner, 2 play, 5 game over message, then 3/4
  results panel (`airdefense_set_state` 0x0649D7).
- A wave ends when the three enemy counts [0x1616], [0x1618] and [0x1619] are all 0; the next wave
  banner follows (sound 8) (`airdefense_check_wave_end` 0x065F77).
- The game is lost (sound 9, game-over message) when [0x1610] − ([0x1615] / 5) × 40 exceeds 0xBE
  (190) (same routine). What the two variables count was not traced; [0x1610] growing towards a
  limit suggests a damage or landing measure, with [0x1615] buying it back *(inferred)*.
- The results panel shows two four-digit numbers: the **score** and the **best score** of the
  session (digits at 0x1623–0x1626 and 0x1627–0x162A, `airdefense_score_digits` 0x064AC9, sixth
  pass). The best [0x1604] is replaced when the score beats it, and [0x1631] then marks a new
  record (`airdefense_update_best` 0x064A9E); it is kept in RAM only *(inferred)*. The score is
  at most 9999 (`airdefense_add_score` 0x064F1B, formerly named `airdefense_draw_score`);
  then A starts a new game and B returns to the menu (`airdefense_draw_results` 0x066024,
  `airdefense_results_input` 0x066217).

## Graphics

*(observed)* A gloomy painted backdrop in purple and blue, a chunky red turret with a grey
barrel, small red enemy sprites, and a green/yellow score font.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 100–165 sample starts per 500 frames through the run.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- Every state change goes through one routine that fades, clears sprites, sets the state and
  resets the frame counter [0x1601] to −1 *(code, `airdefense_set_state`)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `airdefense_main` | 0x09558B | per-frame handler |
| `airdefense_set_state` | 0x0649D7 | state change with fades |
| `airdefense_game_setup` | 0x064B5C | state 0: screen, four diamonds (sprite 0x8F), variables |
| `airdefense_setup_wave` / `airdefense_move_formation` | 0x064CA2 / 0x06513D | colours and formation per wave / sway and descent |
| `airdefense_next_shell_colour` / `airdefense_update_cannon` | 0x065D39 / 0x065541 | shell-colour queue (the four diamonds) / cannon, reload, power-up firing |
| `airdefense_update_capsules` / `airdefense_update_strike` | 0x0662E9 / 0x066788 | power-up capsules / column strike |
| `airdefense_add_score` | 0x064F1B | score + n, 0–9999, drawn |
| [0x1608]–[0x160B] / [0x161B]–[0x161E] | RAM | shell-colour queue / colour weights |
| `airdefense_wave_banner` | 0x065018 | state 1 |
| `airdefense_play_input` | 0x0650DE | state 2: Left/Right move, A fire |
| `airdefense_check_wave_end` | 0x065F77 | wave end and lose test |
| `airdefense_msg_game_over` | 0x065FCD | state 5 |
| `airdefense_draw_results` / `airdefense_results_input` | 0x066024 / 0x066217 | states 3/4 |
| [0x1600] / [0x1601] | RAM | state / frame counter |
| [0x1606] | RAM | banner x |
| [0x1610], [0x1615] | RAM | lose test operands |
| [0x1616], [0x1618], [0x1619] | RAM | enemies left in the wave |
| `airdefense_update_play` / `airdefense_draw_play` | 0x09560B / 0x0955F7 | state 2 updates and drawing |
| `airdefense_spawn_shell` / `airdefense_update_shells` | 0x065861 / 0x065978 | 12 shells at 0x1714; hits lower the enemy counts and score |
| `airdefense_draw_enemies` / `_draw_cannon` / `_draw_shells` | 0x065291 / 0x065485 / 0x065C9A | drawing |
| `airdefense_next_wave` / `airdefense_update_best` | 0x064FF2 / 0x064A9E | wave 1–99; best score |
| [0x1602] / [0x1603] / [0x1604] | RAM | wave / score / best score this session |

## Open questions

- What [0x1615] measures in the lose test; the enemies that land on the road. ([0x1610] is the
  formation's y, which creeps down (`airdefense_move_formation` 0x06513D), so the game is lost
  when the formation gets low enough *(inferred)*. The diamonds are the shell-colour queue; a
  wave lasts until its three enemy counts are 0 *(code)*.)
