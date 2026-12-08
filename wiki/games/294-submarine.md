# Submarine

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 294 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | Mini Game → ACTION, entry 27 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 294` |

A side-scrolling submarine game with two modes: a small yellow submarine travels right through an
underwater passage between rock blocks, avoiding jellyfish and mines *(observed)*.

Program 0x32 is shared with 7 other games: [Ice Hockey](029-ice-hockey.md), [Curling](030-curling.md), [Jumping Ball](288-jumping-ball.md), [Mad Ball](289-mad-ball.md), [Glide Object](291-glide-object.md), [City Battle](292-city-battle.md), Tower Defense. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 294 at 0x0B3D79 calls **`submarine_main` (0x0A215B)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 394 at 0x0B3D8A runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- **Title menu**: four buttons, **SAILOR**, **CAPTAIN**, **SCORES** and **QUIT** (Up/Down and A).
- SAILOR and CAPTAIN each open a grid of 15 level buttons with the mode name on top. Only level 1
  is open; the other 14 show padlocks.
- In play the view scrolls right. Stone blocks line the floor and ceiling and change height;
  black seaweed silhouettes, pale blue jellyfish, spiked sea mines and gold coins appear.
- HUD at the top: **LEVEL 1**, a progress bar that fills from the left, and a score at the right.
- In **CAPTAIN** mode the bottom of the screen also shows two propeller icons at the left and two
  weapon icons with counters at the right, and holding A fired a torpedo forward (frame 340).
  SAILOR mode shows no weapons.
- When the submarine is hit: a yellow box "YOUR SUB SUNK!" with **YOUR SCORE** and **BEST
  SCORE** (180 and 180 in one run, at about frame 1000) and the choices **RETRY** / **QUIT**. QUIT
  went back to the level grid.
- **SCORES** shows a "HIGH SCORES" board with a SAILOR column and a CAPTAIN column, five rows
  each, all empty in a fresh run.

No description of this title was found in the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf)
(cdn-reichelt.de) used for the other Mini
Game articles.

## Controls

| Button | Action |
|--------|--------|
| Up / Down | move the submarine *(inferred)*; in menus, move the cursor *(observed)* |
| A | menus: select *(observed)*. CAPTAIN mode: fire a torpedo *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Title menu → SAILOR / CAPTAIN level grid → play → YOUR SUB SUNK! (RETRY / QUIT); SCORES → high
score board *(observed)*.

## Graphics

*(observed)* A deep blue sea fading to a sandy bottom, grey stone block walls, dark seaweed; a
yellow submarine with a bubble trail; yellow panels with blue frames for the menus.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Only 1 sample start in the first 300 frames (menus), then
68–93 per 300 frames in play and fewer on the result box. Most started waves: 0x1B35FC,
0x1C94B2, 0x1CBBA4.

## Unused content

None found. Levels 2–15 of both modes were locked in a fresh run and were not seen.

## Notes for ports

- Logic every second frame (wait argument 2).
- Two separate high-score lists (SAILOR, CAPTAIN) and a best score; whether they are saved to
  flash was not checked.

### Code map

*(code, bank 3; Gold Miner template)* `submarine_main` (0x0A215B) is the per-frame handler;
`submarine_init` (0x0A1170) runs on entry; `submarine_setup_level` (0x0A1279) is state 600 (music
0x17, wide map, objects, then 601); `submarine_state_play` (0x0A20CB) is state 601;
`submarine_handle_fade_request` (0x0A110F) runs fades from [0x1605]; [0x1608] is the state.
Menu, high-score and unlock routines have not been named.

## Open questions

- What do the two weapon icons and their counters in CAPTAIN mode stand for, and what does B do?
- What unlocks the next level (reaching the end of the progress bar?).
