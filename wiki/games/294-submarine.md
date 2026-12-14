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
- *(code, bank 3, ninth pass; icons observed with `MYAC_POKE`)* **The CAPTAIN weapons and
  pick-ups.** The two counters are **torpedoes** ([0x1668], the icon at x 0x104) and **mines**
  ([0x1665], the spiked-ball icon at x 0x129); firing takes one of each kind into the first free of
  5 shot records, a torpedo from the sub's nose with a speed by the sub's tilt, a mine dropped
  (`submarine_fire_weapon` 0x06EC4D). An "S" icon is a **shield** timer [0x165D]: while it runs,
  hazards do nothing (`submarine_touch_shield_item` 0x09AB71, `submarine_touch_drifting_hazard`
  0x09AF6B). There are pick-ups for each of these (`submarine_touch_torpedo_item` 0x09AA5F,
  `submarine_touch_mine_item` 0x09AC81) and two more: a crosshair timer [0x165E]
  (`submarine_touch_crosshair_item` 0x09AD93) and a propeller timer [0x165F], shown as the two
  propeller icons (`submarine_touch_propeller_item` 0x09AEA3); what those two do was not pinned.
  A hazard touched without the shield makes the sub start sinking.
- When the submarine is hit: a yellow box "YOUR SUB SUNK!" with **YOUR SCORE** and **BEST
  SCORE** (180 and 180 in one run, at about frame 1000) and the choices **RETRY** / **QUIT**. QUIT
  went back to the level grid.
- **SCORES** shows a "HIGH SCORES" board with a SAILOR column and a CAPTAIN column, five rows
  each, all empty in a fresh run.

No description of this title was found in the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf)
(cdn-reichelt.de) used for the other Mini
Game articles.

- *(Tenth pass, code.)* Sea creatures are 85 % from a table of moving kinds and the rest still
  ones; kinds 8 and 9 change palette by the level's parity (`submarine_spawn_creature`
  0x09A168). A vent's bubbles push the sub up (`submarine_update_vent` 0x09A5D5). Hitting a
  creature without the shield bounces the sub back and starts it sinking
  (`submarine_rocks_collide` 0x0A149E).

## Controls

| Button | Action |
|--------|--------|
| D-pad | in play, all four directions change the submarine's velocity *(code, `submarine_handle_input` 0x06F4BA)*; in menus, move the cursor *(observed)*; on the level grids Up/Down move by a row of 5 and Left/Right by one *(code, `submarine_grid_cursor` 0x0B1746)* |
| B | on a level grid or the HIGH SCORES board, back to the title menu (sfx 0x26) *(code)*; on the title menu only the sound |
| A | menus: select *(observed)*. CAPTAIN mode: fire a torpedo *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Title menu → SAILOR / CAPTAIN level grid → play → YOUR SUB SUNK! (RETRY / QUIT); SCORES → high
score board *(observed)*.

*(code, bank 3)* The title menu is state 610 (`submarine_state_title_menu` 0x0B1DCC; cursor
[0x162C] 0–3). The two level grids (`submarine_state_level_grid_a` 0x0B1992 and `_b` 0x0B19A6)
each let the cursor reach only the levels up to a limit, [0x1637] for one grid and [0x1638] for the
other (the highest open level of each mode, *inferred*; which grid is SAILOR was not pinned). A on
an open level stores it in [0x1636], sets the mode [0x1609] to 0 or 1 and goes to state 600 (play
set-up) (`submarine_level_grid_a_input` 0x0B18EF, `_b_input` 0x0B1942). The board is drawn by
`submarine_draw_high_scores` (0x0B1AA6).

A gold coin clears its map object, plays sfx 0x22 and adds 0x19000 to the 32-bit score
[0x160D]/[0x160E] (`submarine_touch_coin` 0x09A98A). The game uses 10-bit fixed point throughout,
so this is 100 points *(inferred)*; the observed score of 180 shows that points also come from
elsewhere *(inferred)*.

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
`submarine_update_sub` (0x06F975) moves the submarine and runs the sinking sequence;
`submarine_update_objects` (0x09B69E) spawns objects ahead of the view and checks pick-ups with nine
per-kind touch handlers (`submarine_check_pickups` 0x09B389); `submarine_draw_hud` (0x0A1D85)
draws the HUD and the result box. `submarine_fire_weapon` (0x06EC4D) fires a torpedo or a mine;
the pick-up handlers are `submarine_touch_torpedo_item` / `_shield_item` / `_mine_item` /
`_crosshair_item` / `_propeller_item` (0x09AA5F / 0x09AB71 / 0x09AC81 / 0x09AD93 / 0x09AEA3). Menu routines are listed under Screens and modes. Where
[0x1637]/[0x1638] are raised (the unlock) was not found. Tenth pass: `submarine_spawn_creature`
(0x09A168) spawns sea creatures, `submarine_update_vent` (0x09A5D5) pushes the sub up over a vent,
and `submarine_rocks_collide` (0x0A149E) bounces it off a creature.

## Open questions

- What the crosshair and propeller pick-ups do. (Answered: the counters are torpedoes and mines; "S" is a shield timer *(code)*.)
- What raises the level limits [0x1637]/[0x1638] (reaching the end of the progress bar?), and what
  else scores besides coins. (Answered: B goes back from the grids and the board.)
