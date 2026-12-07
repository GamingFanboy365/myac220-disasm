# Homeward Journey (HOMEWARD JOURNEY)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 31 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → RELAX, entry 3 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 31` |

A grid puzzle: a sheep has to be steered across a meadow to a flag, past obstacles. Program 0x21
also runs [Minibee](053-minibee.md), [Cartoon Match](055-cartoon-match.md),
[Pirate Landing](255-pirate-landing.md) and other Mini Games (Parking Lot, Dogs, Rolling Box, Hare
Fighter, Pool Party, Bubble Destroyer, Balloon Shooting, Maze Combination, Precipice, Monkeys).

Code entry points *(code, bank 2)*: case 31 of the program's main switch, at 0x08019D, calls
**`homewardjourney_main` (0x0785E7)**, then the frame wait with argument 2 (call at 0x0801A6).

## Gameplay

*(observed)*

- "LEVEL 1". An 8 × 8 grid is drawn on a meadow framed by sand, with trees outside the grid.
- On the grid: a white sheep in the top-left corner, a stone well, a post with a red flag (the
  goal *(inferred)*), a tree stump, and two green plants in pots.
- When a direction was pressed the sheep walked several squares in that direction without
  stopping. When it walked off the edge of the grid, the level restarted from the "LEVEL 1" banner
  with everything back in place. This happened five times in 3 000 frames of the scripted run.
- Whether the sheep stops only when it meets an obstacle (a sliding puzzle) was not confirmed in
  play; the goal was not reached *(observed)*. In code a direction press starts the sheep sliding
  ([0x1603] = 2) and the move ends either at the goal ([0x1603] = 1, sound 12, next level) or when
  the sheep leaves the screen (sound 15, same level again) *(code, bank 2, `homewardjourney_play`
  0x0787DD, `homewardjourney_level_end` 0x078855)*.
- With no input nothing happened and there was no timer.

## Controls

| Button | Action |
|--------|--------|
| D-pad | send the sheep in that direction *(observed)* |
| A, B | no effect seen *(observed)*; the input routine reads only the four directions *(code, `homewardjourney_read_input` 0x078885)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 1 → play → (sheep leaves the grid) → LEVEL 1 again *(observed)*. No level-clear screen
was seen in play. In code the state [0x1600] is 0 level set-up, 1 LEVEL banner, 2 play, 3 level
end; the level [0x1602] goes up after each goal and the game returns to the menu after the eighth
level (index 7): there are **8 levels**, read from flash per level *(code,
`homewardjourney_level_done` 0x07F550)*.

## Graphics

*(observed)* A painted meadow and sandy border, a thin dark grid, and small detailed sprites for
the sheep and objects.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Few sample starts (7–9 distinct waves): a short tune or
ambient loop *(inferred)*. With the emulator build that fixes the song-loop timing, a 2 700-frame
run with no input started 19–32 samples per 300 frames from start to end, with no gap
*(observed)*. Earlier builds stopped all sound partway through this game (an emulator bug, since
fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `homewardjourney_main` | 0x0785E7 | per-frame handler |
| `homewardjourney_level_setup` | 0x0786A6 | state 0: screen, level data, sheep and grid objects |
| `homewardjourney_level_read_data` | 0x078907 | reads the level grid from flash |
| `homewardjourney_play` | 0x0787DD | state 2: input, sliding, goal/fall checks |
| `homewardjourney_read_input` | 0x078885 | starts the slide in a direction |
| `homewardjourney_level_end` / `homewardjourney_level_done` | 0x078855 / 0x07F550 | retry or next level; exit after 8 |
| [0x1600] | RAM | state 0–3 |
| [0x1602] | RAM | level, 0-based (8 levels) |
| [0x1603] | RAM | move result: 0 idle, 1 goal, 2 sliding |
| [0x165D]/[0x165E] | RAM | sheep x/y |
| [0x165F]/[0x1660] | RAM | slide direction |

## Open questions

- Whether obstacles stop the slide (the code only shows the goal and leaving-the-screen ends).
