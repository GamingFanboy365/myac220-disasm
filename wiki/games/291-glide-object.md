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
  (tenths of a second at real time; *(code, ninth pass)*: the level time [0x1600] counts 30 game
  ticks per shown second and is drawn as seconds and tenths, and at the 2-frame wait 30 ticks
  are one real second (bank 3 header notes; the result box in `glideobject_draw_popup` 0x080B7E
  uses the same 30 ticks a second)), **LEVEL 1** at the top right, two vertical
  gauges at the sides, a horizontal progress bar with a chequered flag at the bottom left and a
  heart with five red segments at the bottom right.
- The progress bar filled slowly; the health segments fell from five to two by frame 2600. The
  finish was not reached.
- A run that started level 1 with A at frame 150 and then did not steer: the health [0x162B] went
  5 → 4 → 3 → 2 → 1 → 0 at frames 606, 874, 1 158, 1 378 and 1 584, each from
  `glideobject_glider_hit` (pc 0x08DB38), with the glider's mode [0x1629] at 1 (hurt) for about 58
  video frames (30 game frames) after each hit. At 0 the mode became 3 (crashing), the state went
  to 6 at frame 1 648 and back to the LEVEL SELECT (state 0, then 1) at frame 1 941 *(observed with
  `MYAC_WATCH`)*.

### Rules

*(code, bank 3)*

- A hit by a course object while flying costs 1 health, sfx 0x45, and 30 game frames of hurt
  (mode 1) during which no further hit counts; at 0 health the glider crashes (mode 3), falls for
  0x14 frames, and state 6 fades out to LEVEL SELECT: there are no lives
  (`glideobject_glider_hit` 0x08DB28, `glideobject_draw_glider` 0x080FA4,
  `glideobject_state_crashed` 0x08E356).
- A heart (record 0x1874, placed at random by `glideobject_spawn_heart` 0x08D804) is taken with
  sfx 0x22 (`glideobject_take_heart` 0x08DE50); that it restores health is *inferred*.
- The course objects come from the level's object stream as the course advances, with six kinds
  (`glideobject_spawn_objects` 0x08D9B8, `glideobject_check_collisions` 0x08E21F).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to steer, and the aim as reaching the destination fast but safely.

## Controls

| Button | Action |
|--------|--------|
| D-pad | steer *(observed: the glider moved sideways with Left/Right)* |
| A | on LEVEL SELECT, start the lit level *(observed)*; in play not determined (the side gauge may be a boost) |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL SELECT → LEVEL 1 → play → (crash) → LEVEL SELECT *(observed)*. The state [0x1601] (table
0xC4A7 of `glideobject_main`) is 0–1 LEVEL SELECT, 2 level set-up, 3 intro (the course scrolls in
with the banner), 4 play, 5 level clear, 6 crashed *(code; 0, 1, 2, 3, 4, 6, 0 observed in that
order, A at frame 150)*. Earlier versions of this article numbered set-up, play and clear 1, 3 and
4. In code there is a second page: **25 levels**, 1–15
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
| `glideobject_select_setup` / `glideobject_select_input` | 0x08CBF1 / 0x08CC5F | states 0–1: LEVEL SELECT (two pages); A start, B leave |
| `glideobject_draw_level_grid` | 0x080324 | level numbers of the page |
| `glideobject_level_setup` | 0x08D247 | state 2: screen, map view, level variables |
| `glideobject_state_intro` | 0x08D365 | state 3: the course scrolls in, then state 4 with the time at 0 |
| `glideobject_state_play` / `glideobject_player_input` | 0x08D389 / 0x08D46F | state 4: D-pad, faster when held |
| `glideobject_scroll` | 0x08D551 | 2–5 lines a frame, faster the higher the glider |
| `glideobject_draw_speed_gauge` | 0x0813A0 | right-hand gauge: scroll speed from the height |
| `glideobject_state_clear` | 0x08E235 | state 5: A stores the best time, opens the next level |
| `glideobject_state_crashed` | 0x08E356 | state 6: fade-out, then LEVEL SELECT |
| `glideobject_glider_hit` / `glideobject_take_heart` | 0x08DB28 / 0x08DE50 | health − 1, hurt or crash / heart pick-up |
| `glideobject_draw_play` | 0x08D39D | banner, time, health, gauges, progress bar, glider, objects |
| [0x1601] / [0x1600] | RAM | state / frame counter (the level time) |
| [0x1620] / [0x1621] | RAM | chosen level / highest open level (max 24: 25 levels) |
| 0x1607[level] | RAM | best time per level |
| [0x1623] / [0x1624] | RAM | glider x / y |
| [0x1629] / [0x162A] / [0x162B] | RAM | glider mode (0 flying, 1 hurt, 3 crashing) / its timer / health (5 at the start) |

## Open questions

- What the left-hand gauge shows (*(code, ninth pass)*: while the glider is in mode 2 it shows a
  countdown of that mode's timer [0x162A], `glideobject_draw_mode2_timer` 0x08136A; what mode 2
  is was not found); whether A does anything in play (it is read on the clear
  screen). The right-hand gauge (speed from height) and the second page (levels 16–25) are
  settled above *(code)*.
