# Gigi Cooking (GIGI COOKING)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 443 |
| Program ID | 0x53 |
| Flash bank | 5 |
| Menu path | Mini Game → VENTURE, entry 21 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 443` |

A cooking game against a time bar: the player picks kitchen tools from a rack to prepare dishes
(missions). Program 0x53 is shared only with the hidden [Heroic Prince](257-heroic-prince.md)
(catalog 257, also in bank 5); Gigi Cooking is the only listed game in it.

Code entry points *(code, bank 5)*: case 443 of the program's main switch, at 0x08FD71, calls
**`gigicooking_main` (0x0956F8)**, then the frame wait with argument 2 (call at 0x08FD7A).

## Gameplay

*(observed)*

- "START" on a silver oval, then play. HUD along the bottom: **LEVEL 01**, **MISSION 01/02**,
  **SCORE 00000**; a tall **Time** bar on the right edge, yellow at the bottom and orange above,
  that runs down.
- The kitchen: a red-and-white awning with hearts, shelves of jars, a rack of hanging tools
  (spatulas, ladles, whisk, knives and more), a purple hob with a frying pan, a pink worktop with a
  plate and a mixing bowl. A dark-haired girl in a small chef's hat stands behind the worktop.
- One tool on the rack is outlined in yellow (the current choice). Using tools put ingredients in
  the pan and on the plate: a fish was fried and plated, then a steak. Each step gave **+20**
  (SCORE 20, then 40), and MISSION went from 01/02 to 02/02 after the fish. Speech bubbles with short
  "OK"/"NO" style text appeared over the girl.
- When the Time bar ran out: **GAME OVER** on the silver oval, then the main menu. In the scripted
  run this came at about frame 1 250 (log exit at 1 368); with no input the bar lasted until about
  frame 3 000, so wrong actions seem to cost time *(inferred)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the yellow outline along the tool rack *(observed)* |
| A | use the chosen tool *(observed: the cooking steps followed A presses)* |
| Up, Down, B | not read: the input routine reads only Right, Left and A *(code, `gigicooking_read_input` 0x0926DD)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

START → missions → GAME OVER → main menu *(observed)*. Mission 2 was not finished, so the level
clear screen and level 2 were not seen in play.

In code *(bank 5, `gigicooking_run_state` 0x095799)* the state [0x1602] is 0 round set-up (round
data from tables 0xEF82/0xEFA0 by the round [0x1603], sound 0x68), 1 play (input, update, draw), 2
round end, 3 exit after a failure. At a round end the game either returns to the menu or keeps
the best value [0x1607] = max([0x1607], [0x1606]), plays sound 0x69 and goes on to the next round;
the round number wraps after 0x1D, so there are **30 rounds** in the table, played in a loop
*(code, `gigicooking_round_end` 0x0928C1)*. How rounds map to the LEVEL and MISSION numbers on
screen was not traced.

## Graphics

*(observed)* A pastel kitchen in pink, purple and red with detailed utensils, a large chibi cook,
and a green-framed HUD strip with dark lozenge counters.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 70–95 sample starts per 500 frames during play. With
the emulator build that fixes the song-loop timing, a 2 700-frame run with no input started 38–50
samples per 300 frames from start to end, with no gap *(observed)*. Earlier builds stopped all
sound partway through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- The game RAM 0x1600–0x16FC is cleared at start and the random generator is seeded from the
  frame counter [0x2044] *(code, `gigicooking_init` 0x09571B)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `gigicooking_main` | 0x0956F8 | per-frame handler |
| `gigicooking_run_state` | 0x095799 | switch on the state |
| `gigicooking_round_setup` | 0x0927BB | state 0 |
| `gigicooking_read_input` / `gigicooking_draw` | 0x0926DD / 0x092733 | state 1 |
| `gigicooking_round_end` | 0x0928C1 | state 2 |
| `gigicooking_exit_after_fail` | 0x092960 | state 3 |
| `gigicooking_draw_pan` / `gigicooking_draw_bowl` / `gigicooking_draw_plate` | 0x06ABF7 / 0x06AC27 / 0x06ACDF | the pan, bowl and plate seen on level 1 *(observed: each hidden by a RETF patch)* |
| `gigicooking_draw_pan_2` / `gigicooking_draw_bowl_2` / `gigicooking_draw_plate_2` | 0x06AC0F / 0x06AC83 / 0x06AD2F | second copies (containers 0x1637, 0x164B, 0x165F), not seen on level 1 |
| 0x162D–0x1668 | RAM | six container records of 10 words: pan, pan 2, bowl, bowl 2, plate, plate 2 |
| [0x1600] | RAM | frame counter |
| [0x1602] | RAM | state 0–3 |
| [0x1603] | RAM | round 0–29 |
| [0x1606] / [0x1607] | RAM | value of this round / best value |

## Open questions

- The recipe for each mission, how many missions per level, and what a wrong tool does.
