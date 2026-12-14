# On Fire (ON FIRE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 96 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → VENTURE, entry 8 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 96` |

A maze game with a small white creature, blocks of green and two spiky orange objects. The goal
was not worked out in the scripted runs. Program 0x13 also runs [Soda Pop](088-soda-pop.md),
[Follow Me](095-follow-me.md), [Color Bead Loops](087-color-bead-loops.md),
[Magnet Boy](099-magnet-boy.md) and other Mini Games.

Code entry points *(code, bank 1)*: case 96 of the program's main switch, at 0x0C3D35, calls
**`onfire_main` (0x03DAA8)**, then the frame wait with argument 2 (call at 0x0C3D3E).

## Gameplay

*(observed)*

- "LEVEL 01" banner. HUD: "LEVEL 01" at the top centre and **LIFE 05** at bottom right.
- The level is a brown dirt area inside a border of grey stones. Green tiles form a winding shape
  in the middle and two solid blocks at right; grey stones stand inside the shape, and two orange
  spiky round objects sit at the ends of its arms. A white creature with pink ears starts at the
  left edge.
- In the scripted run the creature moved right, turned black (charred), and "YOU DIED!" appeared;
  LIFE dropped by one and the level restarted from the "LEVEL 01" banner. This happened four times
  (LIFE 05 → 01) in 3 000 frames, each time shortly after Right had been held.
- Once a thin red and yellow beam was seen coming out of the creature (frame 1 875). It was
  first taken for a shot; from the code it is most likely the creature's burning trail (see
  *Rules*) *(inferred)*.
- With no input nothing moved and LIFE stayed at 05 for 3 000 frames: there is no timer.

### Rules *(code, bank 1, eighth pass)*

- The map is 13 × 18 tiles of 16 pixels: stone, earth, **green tiles** (they burn and become fire
  spots), **orange spiky balls** (the targets), two other object kinds not in level 1, and a kind
  that puts fire out.
- The creature leaves a **trail** of its last positions (0x1E long at the start, one shorter every
  60 frames). About 0x1E frames after it first moves, the far end of the trail starts **burning**,
  and the burning end follows the path the creature took toward it
  (`onfire_draw_burning_end` 0x03FA57).
- Fire spreads from the burning end, burning objects and fire spots to neighbouring green tiles,
  spiky balls and kind-6 objects (`onfire_spread_fire` 0x03F6CF, sfx 0x8C); a kind-2 tile next to
  the burning end puts it out (`onfire_fire_check_out` 0x03FB58, sfx 0x8B).
- **Winning:** the level is clear when every spiky ball is burning
  (`onfire_check_level_clear` 0x03FF24).
- **Dying:** the creature dies when the burning end comes within 2 pixels of it, when it stands on
  a burning tile, or next to certain burning tiles (`onfire_creature_check_death` 0x03FE1F, sfx
  0x18). That is the charring seen in play after Right was held.
- **Keys:** only the directions are read, singly or in diagonal pairs (eight directions;
  `onfire_read_keys` 0x03DE22). A and B are not read.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the creature in eight directions (diagonals with two keys) *(observed; short taps only turned it; code 0x03DE22)* |
| A, B | not read *(code, 0x03DE22)*. *(observed)* With A pressed every 20 frames from frame 300 to 900 and no direction, the creature stayed at x 0x18, y 0x7E, standing (direction 8), and no fire was lit ([0x1637] stayed −1); the old guess "A probably fires" was wrong |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 01 → play → YOU DIED! → LEVEL 01 again *(observed)*. Game over at LIFE 00 and level 2 were
not reached in play. In code a lost life restarts the level while lives are left, else a GAME
OVER banner blinks and the game returns to the menu; a cleared level leads to the next, and after
**level 8** a final banner shows before the menu *(code, bank 1, `onfire_life_lost` 0x03DFBF,
`onfire_level_clear` 0x03DDA2)*.

## Graphics

*(observed)* A single-screen top-down level: blue-grey boulders, brown earth, bright green
studded tiles, orange spiked balls, red "LEVEL"/"LIFE" text and a pink "LEVEL 01" / "YOU DIED!"
banner. The screen fades to dark before a restart.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 110–125 sample starts per 500 frames with or without
input. Only 9–11 distinct waves, so probably a short music loop *(inferred)*. With the emulator
build that fixes the song-loop timing, a 2 700-frame run with no input started 66–80 samples per
300 frames from start to end, with no gap *(observed)*. Earlier builds stopped all sound partway
through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `onfire_main` / `onfire_init` | 0x03DAA8 / 0x03DAFE | per-frame handler / set-up on entry |
| `onfire_setup_level` | 0x03DB70 | state 0: scene for the level |
| `onfire_level_intro` | 0x03E0A2 | state 1: LEVEL nn banner, 90 frames |
| `onfire_play` | 0x03DD65 | state 2: one frame of play |
| `onfire_level_clear` / `onfire_all_clear_exit` | 0x03DDA2 / 0x03DF52 | state 3: next level / state 4 after level 8 |
| `onfire_life_lost` | 0x03DFBF | state 6: YOU DIED!, retry while lives > 0 |
| `onfire_game_over_exit` | 0x03E035 | state 5: GAME OVER → menu |
| [0x1601] / [0x1600] | RAM | screen state / frames in the state |
| [0x1602] | RAM | level (8 levels) |
| [0x1606] | RAM | lives (LIFE) |
| `onfire_read_keys` | 0x03DE22 | directions only |
| `onfire_update_objects` | 0x03E149 | targets, fire spots, objects, trail, burning end, fire |
| `onfire_draw_burning_end` / `onfire_draw_trail` | 0x03FA57 / 0x03F878 | the burning end closes in / the trail |
| `onfire_spread_fire` / `onfire_fire_check_out` | 0x03F6CF / 0x03FB58 | fire spreads / is put out |
| `onfire_creature_check_death` / `onfire_check_level_clear` | 0x03FE1F / 0x03FF24 | death / all spiky balls burning |
| 0x1639 / 0x160B / 0x1934 | RAM | map 13 × 18 / creature record / trail |

## Open questions

- What the two object kinds not in level 1 look like. (Answered from code: burn every spiky ball;
  the burning trail kills the creature; A is not read *(code, observed)*.)
