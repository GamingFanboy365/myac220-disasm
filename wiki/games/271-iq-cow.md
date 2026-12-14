# IQ Cow (IQ COW)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 271 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → RELAX, entry 17 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 271` |

A programming puzzle: the player builds a list of arrow moves for a cow, then presses GO, and
the cow should walk round a fence to a trophy. Program 0x31 also runs
[Throw the Coins](285-throw-the-coins.md), [Cafeteria](270-cafeteria.md),
[Water Rescue](273-water-rescue.md), [Heroboy](276-heroboy.md) and other Mini Games.

Code entry points *(code, bank 3)*: case 271 of the program's main switch, at 0x0B3B73, calls
**`iqcow_main` (0x0917D3)**, then the frame wait with argument 2 (call at 0x0B3B7C).

## Gameplay

*(observed)*

- "LEVEL 1". The field is a sandy checked meadow framed by grass. A cow's head is at the top
  centre, a gold trophy at the left, and a long wooden fence runs across the middle between them.
- The wooden panel at the bottom holds two arrow buttons (**down** and **left**), a row of
  empty command slots in two rows, a **GO** button, a **RESTART** button, a counter **0/10**
  (probably commands used out of 10 *(inferred)*; in code the number is [0x1609], drawn as "10"
  when above 9 by `iqcow_draw_panel` 0x09113C), and a trophy outline.
- A white glove pointer moves freely over the whole screen, including the panel. In code the D-pad
  speeds it up to 6 px per frame; it stops at the screen edges and when the D-pad is released
  (`iqcow_pointer_input` 0x090468).
- In the runs no command was added to the slots: A pressed with the pointer near the arrow
  buttons did not fill a slot. So GO, the cow's movement and the end of a level were not seen.
- There is no timer: nothing changed in 3 000 frames with no input.

The arrow buttons offered on level 1 (down and left) suit a route under the fence and across to
the trophy *(inferred)*.

*(code, bank 3, tenth pass)*

- A on a command tile picks it up into the glove ([0x1612], sfx 0x0B); pressing GO runs the cow
  (`iqcow_pointer_click` 0x09057D). Hitting the stop at (0xF3, 0xE0) restarts the level; a level
  is won by the last scripted step at x > 0x11D (`iqcow_scripted_move` 0x0914F6).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove pointer *(observed)* |
| A | press the button under the pointer *(inferred; no effect was seen in the runs)* |
| B | not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 1 → command entry *(observed)*. Running a program and later levels were not seen. In code
there are **10 levels**: `iqcow_build_level` (0x0902F0) switches on the level through a table of
ten cases (0x90BD), placing the cow from the table 0x8BCE and loading that level's object list. The
LEVEL banner blinks for 0x55 frames before play (`iqcow_level_banner` 0x09005B) *(code)*.

## Graphics

*(observed)* Bright pixel art: a checked sand field, leafy borders, a wooden plank panel with
carved buttons, a small cow and a gold trophy.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 180–210 sample starts per 500 frames through the run;
the scripted and idle runs started exactly the same samples (1 150 each), so the inputs caused no
sound.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 3; Gold Miner template)*

| Routine or RAM | Address | Role |
|---|---|---|
| `iqcow_main` / `iqcow_init` | 0x0917D3 / 0x0900B6 | per-frame handler / set-up on entry (music 1) |
| `iqcow_setup_level` | 0x0903F8 | state 600: palette, map, level set-up |
| `iqcow_state_play` | 0x091627 | state 601: updates, drawing and the A key (0x09149E) |
| `iqcow_state_level_end` | 0x091644 | state 602: result, then next level (600) or exit (604) |
| `iqcow_handle_fade_request` | 0x090000 | fade request in [0x1602] (0x3DE in, 0x3DF out) |
| `iqcow_level_banner` | 0x09005B | LEVEL n for 0x55 frames, then state 601 |
| `iqcow_build_level` / `iqcow_reset_cow` / `iqcow_load_objects` | 0x0902F0 / 0x090285 / 0x090193 | 10 levels: cow start, object list |
| `iqcow_pointer_input` | 0x090468 | glove speeds up to ±6 px a frame |
| `iqcow_draw_panel` / `iqcow_draw_scene` | 0x09113C / 0x09149E | panel with the commands-used number / scene |
| [0x1605] / [0x1607] | RAM | state 600–604 / level |
| [0x1609] | RAM | commands used (the n/10 counter) |
| [0x161E] / [0x161F] / [0x1626] | RAM | cow x / y / direction code 0x190–0x194 |
| [0x1615] / [0x1616] | RAM | glove x / y |
| `iqcow_pointer_click` / `iqcow_scripted_move` | 0x09057D / 0x0914F6 | A picks a command into the glove, GO runs / win past x 0x11D |

## Open questions

- How a placed command is entered on the board (A picks a command tile into the glove *(code)*),
  how a command repeats
  (moves one square or until blocked). (Answered: 10 levels *(code)*.)
