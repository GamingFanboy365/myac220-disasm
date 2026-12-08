# Glide Object

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 291 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | Mini Game → ACTION, entry 26 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 291` |

A top-down speed run: a small yellow glider races up a scrolling stone floor, steering round
spiked blocks, against a stopwatch *(observed)*.

Program 0x32 is shared with 7 other games: [Ice Hockey](029-ice-hockey.md), [Curling](030-curling.md), [Jumping Ball](288-jumping-ball.md), [Mad Ball](289-mad-ball.md), [City Battle](292-city-battle.md), Tower Defense, [Submarine](294-submarine.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 291 at 0x0B3D2B calls **`glideobject_main` (0x08CAF0)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 391 at 0x0B3D3C runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- The game opens on a **LEVEL SELECT** screen: tiles 1–15 in three rows and a small arrow below
  them. Only tile 1 is lit; Right and Down did not move the cursor, so levels 2–15 are locked at
  first *(observed; whether they unlock after a clear was not tested)*. A starts the level.
- In play the floor of brown tiles scrolls downwards. Obstacles are orange-brown spiked diamond
  blocks, alone at first and later joined into V shapes and diamond rings. Red hearts can be
  picked up.
- HUD: a digital stopwatch at the top centre that counts up about 17 units per 100 frames
  (tenths of a second at real time, *inferred*), **LEVEL 1** at the top right, two vertical
  gauges at the sides, a horizontal progress bar with a chequered flag at the bottom left and a
  heart with five red segments at the bottom right.
- The progress bar filled slowly; the health segments fell from five to two by frame 2600. The
  finish was not reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to steer, and the aim as reaching the destination fast but safely.

## Controls

| Button | Action |
|--------|--------|
| D-pad | steer *(observed: the glider moved sideways with Left/Right)* |
| A | on LEVEL SELECT, start the lit level *(observed)*; in play not determined (the side gauge may be a boost) |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL SELECT → LEVEL 1 → play *(observed)*. In code there is a second page: **25 levels**, 1–15
on the first page and 16–25 on the second, reached by moving past 15 (`glideobject_select_input`
0x08CC5F). A cleared level stores its time as the best if lower and opens the next level
(`glideobject_state_clear` 0x08E235); B on LEVEL SELECT leaves to the menu *(code, bank 3)*.

## Graphics

*(observed)* A brown tiled floor with darker paths, navy-and-silver HUD frames, small sprites for
the glider, blocks and hearts; a light blue level-select screen with numbered tiles.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 60–71 sample starts per 300 frames to frame 2100. Most
started waves: 0x1B3EA8, 0x1D13D0, 0x1ABD76.

## Unused content

- **An unused in-game main menu** *(code, bank 3; shown in the emulator)*: right after the
  game's state routines sits 0x08E38C (`glideobject_unused_menu_setup`), which nothing calls. Run
  by a patch, it shows a blue screen titled "MAIN MENU" with "PLAY", "HOW TO PLAY" and "QUIT"
  buttons *(observed)*. States 7, 8 and 9 of `glideobject_main`'s switch on [0x1601] are never
  set and are stubs (empty; sprite clear; D-pad read); state 9 may be what is left of the menu's
  input *(inferred)*. Command and details: [Games: unused content](../unused-content-games.md).
- The level select shows 15 levels; only level 1 was playable in a fresh run, and the rest were
  not reached, so their contents were not checked.

## Notes for ports

- Logic every second frame (wait argument 2).
- Level unlock state: kept in RAM ([0x1621], best times at 0x1607 + level) *(code)*; whether it
  survives leaving the game (or a power cycle) was not checked.
- The glider's height sets the scroll speed (2–5 lines a frame; higher on screen = faster), and
  the right-hand gauge shows it *(code)*.

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `glideobject_main` / `glideobject_init` | 0x08CAF0 / 0x08CB48 | per-frame handler / set-up on entry (music 0x0E) |
| `glideobject_select_setup` / `glideobject_select_input` | 0x08CBF1 / 0x08CC5F | state 0: LEVEL SELECT (two pages); A start, B leave |
| `glideobject_draw_level_grid` | 0x080324 | level numbers of the page |
| `glideobject_level_setup` | 0x08D247 | state 1: screen, map view, level variables |
| `glideobject_state_play` / `glideobject_player_input` | 0x08D389 / 0x08D46F | state 3: D-pad, faster when held |
| `glideobject_scroll` | 0x08D551 | 2–5 lines a frame, faster the higher the glider |
| `glideobject_draw_speed_gauge` | 0x0813A0 | right-hand gauge: scroll speed from the height |
| `glideobject_state_clear` | 0x08E235 | state 4: A stores the best time, opens the next level |
| [0x1601] / [0x1600] | RAM | state / frame counter (the level time) |
| [0x1620] / [0x1621] | RAM | chosen level / highest open level (max 24: 25 levels) |
| 0x1607[level] | RAM | best time per level |
| [0x1623] / [0x1624] | RAM | glider x / y |

## Open questions

- What the left-hand gauge shows; whether A does anything in play (it is read on the clear
  screen). The right-hand gauge (speed from height) and the second page (levels 16–25) are
  settled above *(code)*.
