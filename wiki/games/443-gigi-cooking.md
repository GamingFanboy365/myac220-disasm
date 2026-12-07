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
| Up, Down, B | effect not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

START → missions → GAME OVER → main menu *(observed)*. Mission 2 was not finished, so the level
clear screen and level 2 were not seen.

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

## Open questions

- The recipe for each mission, how many missions per level, and what a wrong tool does.
