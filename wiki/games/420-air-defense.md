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

- HUD: a row of four red diamonds in a blue frame at top left (lives or shield *(inferred)*) and
  **Score 0000** at top right.
- The scene is a dark street at dusk: purple sky, a chain-link fence, a pile of bricks, a
  graveyard silhouette and smoke behind, a road with yellow lane marks at the bottom.
- Red creatures with skull faces float down from the top, some carried by parachute-like
  canopies; small red figures were also seen landing on the road and walking (frames 1 500 and
  2 000), and a red bomb or capsule falling.
- Hits scored about 20 points each (0 → 20 → 40 → 61 → 82 → 103 ...; the odd values suggest
  some hits are worth 21 *(observed values; the rule not determined)*). SCORE reached 182 in
  3 000 frames.
- The four diamonds did not change in 3 000 frames, so what costs a life was not seen.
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
  at most 9999 (`airdefense_draw_score` 0x064F1B);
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

- What the diamonds count and what [0x1610] and [0x1615] measure (the lose test above); the
  enemies that land on the road. A wave lasts until its three enemy counts are 0 *(code)*.
