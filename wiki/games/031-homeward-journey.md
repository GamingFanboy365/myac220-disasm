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
  In code the level is a 9 × 9 cell array at 0x1606, cells 0x17 pixels apart *(code:
  `homewardjourney_find_sheep` 0x078E33, `homewardjourney_draw_grid` 0x07F168)*. Row and column 0
  lie outside the drawn grid: the sheep starts in cell (1, 1), the top-left drawn square, and
  sliding Up from there it crossed one more cell above the drawn grid before the game marked it
  as off the edge *(observed: [0x165B] 1 → 0 at frame 344, then [0x1603] = 2)*.
- On the grid: a white sheep in the top-left corner, a stone well, a post with a red flag (the
  goal *(inferred)*), a tree stump, and two green plants in pots.
- The decoration outside the grid depends on the level mod 4: two trees (sprite 0x2B) on levels
  1, 5, 9, …; nothing on levels 2, 6, …; sets of sprite 0x2D and of sprite 0x2E on the other two
  (`homewardjourney_draw_decor` 0x07F082) *(code, tenth pass; the level-1 trees observed)*.
- When a direction was pressed the sheep walked several squares in that direction without
  stopping. When it walked off the edge of the grid, the level restarted from the "LEVEL 1" banner
  with everything back in place. This happened five times in 3 000 frames of the scripted run.
- **It is a sliding puzzle.** The sheep moves one pixel per game tick (every 2 frames) and, each
  time it has crossed a cell (0x17 pixels), looks at the next cell: an empty cell keeps it going,
  an obstacle (cell kinds 1–0xD) stops it in front, and the home cell (0xE) ends the level. It
  also reaches home when it stops next to the home cell *(code: `homewardjourney_move_sheep`
  0x084A2B, `homewardjourney_look_ahead` 0x08493C)*. Observed: Right from the start slid four
  cells (column 1 → 5, one cell every 46 frames, frames 344–482) and stopped in front of the
  potted plant; Down then slid four cells (row 1 → 5, frames 744–882). The goal was not reached.
- **Off the edge.** [0x1603] becomes 2 only when the next cell is off the grid; the sheep then
  slides off the screen, sound 15 plays and the same level starts again *(code: 0x084A2B,
  `homewardjourney_play` 0x0787DD, `homewardjourney_level_end` 0x078855; observed: [0x1603]
  stayed 0 during both ordinary slides above, and went to 2 at frame 344 on the slide Up off the
  top, with the level restarting at frame 438)*. Reaching home sets [0x1603] = 1, sound 12, and
  the next level follows *(code)*. An earlier version of this page said [0x1603] = 2 marked any
  slide; the emulator shows it does not.
- A new direction is taken only while the sheep stands still ([0x1660] = 0) *(code:
  `homewardjourney_read_input` 0x078885)*.
- **Random orientation.** When a level is first loaded its layout is copied in one of four
  orientations picked at random *(code: `homewardjourney_random_grid_turn` 0x078A56, rand % 4)*.
  The call is skipped while [0x1605] = 1; that flag is set after falling off (0x078876) and
  cleared when the next level starts (0x07F5BE), so a retry keeps the same layout *(code;
  observed: the layout after the restart at frame 440 matched the first one, and 0x078A56 was
  not reached again)*.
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
| `homewardjourney_random_grid_turn` | 0x078A56 | layout turned one of four ways on first load |
| `homewardjourney_find_sheep` | 0x078E33 | start cell (0xF) → sheep cell and pixel position |
| `homewardjourney_draw_grid` | 0x07F168 | obstacles, home and sheep (`draw_tile` 0x07F290, `draw_home` 0x07F2C3, `draw_sheep` 0x07F34C) |
| `homewardjourney_look_ahead` | 0x08493C | next cell: empty, obstacle, home or off the grid |
| `homewardjourney_move_sheep` | 0x084A2B | one pixel a tick; per cell asks `look_ahead` |
| 0x1606 | RAM | 9 × 9 level grid: 0 empty, 1–0xD obstacles, 0xE home, 0xF sheep start |
| [0x1603] | RAM | 0 play, 1 home reached, 2 off the edge *(observed: stays 0 during an ordinary slide)* |
| [0x1605] | RAM | 1 after a fall: keep the layout's orientation on the retry |
| [0x165B]/[0x165C] | RAM | sheep cell row/column *(observed)* |
| [0x165D]/[0x165E] | RAM | sheep pixel x/y *(observed)* |
| [0x165F] | RAM | facing 0–3 |
| [0x1660] | RAM | 1 while moving *(observed)* |
| [0x1661] | RAM | step counter within a cell |
| `homewardjourney_draw_decor` | 0x07F082 | decoration outside the grid by level mod 4 |

## Open questions

- Reaching home and the level-clear screen have not been seen in the emulator.
