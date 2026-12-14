# X Training (X TRAINING)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 224 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → TABLE, entry 17 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 224` |

A dodging game: a small red ball in the middle of a stone floor must avoid swarms of coloured bullets
that fly in from the edges, for as long as possible *(observed)*. The menu shows the name as
"X TRAINING", while the menu's name string is `TRAINING`
([docs/game-list.md](../../docs/game-list.md)); the Denver list for another handheld also calls it
"X Training". Inside the game no title is drawn *(observed)*.

Program 0x41 is shared with 16 other games: [Cake Party](215-cake-party.md), [Cartoon Puzzle](216-cartoon-puzzle.md), [Good Fisherman](218-good-fisherman.md), [Jumping Eggs](219-jumping-eggs.md), [Motocross](220-motocross.md), [Open Gold Box](221-open-gold-box.md), [Seize Jewelry](222-seize-jewelry.md), [Super Brick](223-super-brick.md), [Super Porter](225-super-porter.md), [Gas Station](226-gas-station.md), [Super Pizza](227-super-pizza.md), [Dodgeball](228-dodgeball.md), [Greedy Girl](229-greedy-girl.md), [Panda Labyrinth](230-panda-labyrinth.md), [Beach Volleyball](231-beach-volleyball.md), [Cake Store](232-cake-store.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 224 at 0x08E40D calls **`xtraining_main` (0x079655)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 324 at 0x08E41B runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "READY", then "GO!". The red ball sits in the centre; small dots in many colours enter from all edges and
  stream toward it.
- Up and Right moved the ball (held 50 frames each).
- One touch ends the run: a dark burst, "GAME OVER!", then a **RANKING** table with **NO.**, **NAME**,
  **TIME**: Com1 18.000, Com2 15.000, Com3 12.000, Com4 10.000, Com5 08.000, and the prompts **A REPLAY**
  and **B EXIT**. A started a new run.
- In the generic run the ball lasted about 150 frames (GO! at frame 200, GAME OVER! by frame 350).
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move; the longer one avoids the bullets, the higher the rating.

*(code, bank 4, tenth pass)*

- The time steps once every 0x1E game frames, and more shots join at each step
  (`xtraining_count_time` 0x0795BE). Shots are of kind rand(7) and aimed at the player
  (`xtraining_spawn_shots` 0x078912); a shot within 7 pixels of the player hits him
  (`xtraining_update_shots` 0x079001).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the ball *(observed for Up and Right)* |
| A | on the ranking: replay *(observed)* |
| B | on the ranking: exit, per the screen; not tested |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

READY → GO! → play → GAME OVER! → RANKING (A replay / B exit) *(observed)*.

## Graphics

*(observed)* Dark blue stone floor framed by grey boulders; tiny bullet sprites; orange outlined lettering; green ranking panel.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 224 -f 2400`, no input)* Sample starts per 300 frames: 85, 95, 119, 108, 108, 114, 106, 95;
19 distinct waves; most started: 0x1874C7, 0x172D4B, 0x18C985. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

Nothing confirmed. The dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) lists one unreached 664-word routine in bank 4 (0x078B8A) that uses `rand` and the variables 0x1612/0x1616/0x1617 *(code)*. None of it was run, so whether it draws anything is not known; see [Games: unused content](../unused-content-games.md). Whether a good time enters the ranking with a player name (the table holds only "Com" names) was not reached.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 4; Gold Miner template)* `xtraining_main` (0x079655) is the per-frame handler;
`xtraining_init` (0x078705) runs on entry (music 9); `xtraining_play_frame` (0x079641) is state 0
of [0x1601]; `xtraining_handle_fade_request` (0x078E8D) runs fades from [0x1600]. It shares its
aiming code with Gold Miner (`xtraining_velocity_toward`, same code as `goldminer_velocity_toward`
0x075583). The timer and ranking routines have not been named.

*(code, tenth pass)*

| Routine or RAM | Address | Role |
|---|---|---|
| `xtraining_count_time` / `xtraining_spawn_shots` / `xtraining_update_shots` | 0x0795BE / 0x078912 / 0x079001 | time step every 0x1E frames, more shots / aimed shots / hit within 7 px |

## Open questions

- Times are shown to three decimals; the time steps every 0x1E game frames *(code)*, but how the
  shown value is formed was not followed.
- Does B exit to the menu?
