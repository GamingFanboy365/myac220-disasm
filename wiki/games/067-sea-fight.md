# Sea Fight (SEA FIGHT)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 67 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → PUZZLE, entry 10 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 67` |

A sea battle on a grid: the player's white-sailed ship sits in the middle while purple-sailed
pirate ships close in step by step; when two pirates run into each other they become a wreck and
the player scores *(observed)*. The chase-and-collide idea resembles the old computer game
Chase / BSD *robots*, where pursuing robots are destroyed by colliding with each other (checked
with a web search: [Wikipedia, "Chase (video game)"](https://en.wikipedia.org/wiki/Chase_(video_game)));
no link between the two was checked. Program 0x12 also runs
[Big Shot Checker](064-big-shot-checker.md), [Pocket Change](080-pocket-change.md),
[Brain Challenge](082-brain-challenge.md), [Robot War](056-robot-war.md),
[West Cowboy](061-west-cowboy.md), [Cups Changing](058-cups-changing.md),
[Polar Slot Machine](081-polar-slot-machine.md), [Mini Soccer](083-mini-soccer.md) and other
Mini Games.

Code entry points *(code, bank 1)*:

- `main` case 67 at 0x0C3BA3 calls **`seafight_main` (0x07FBF6)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` (0x0CB886) with argument 1 (call at 0x0C3BAC).
- The twin case 167 at 0x0C3BB1 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- "START", then a sea grid of about 10 × 10 squares with a whirlpool in each corner and three
  small green islands. HUD on a parchment scroll at the left: **SCORE 00000**, three ship's-wheel
  icons (two lit, one dark at the start), a drawing of a galleon, and **LEVEL 1** on a round dial.
- Pirate ships (purple sails) start near the edges; the player's ship starts in the middle.
- The pirates move only after the player acts: nothing moved while the D-pad alone was pressed;
  after A or B the pirates sailed one step closer (wakes visible). The game is probably
  turn-based *(inferred)*.
- A showed a target ring next to the player's ship. B fired cannonballs from both sides of the
  ship (black balls, then white splashes).
- In the generic run two pirates crashed into each other next to the player: a wreck with a skull
  stayed on the square, **SCORE 00300** appeared, and one more wheel icon went dark. A different
  ship with a green flag then appeared at the bottom edge.
- *(code, bank 1)* The ship's wheels are the **lives**: one lit wheel per life, 2 at the start, up
  to 3 drawn (`seafight_draw_lives` 0x0706A5). The state machine has a player turn (state 2) and a
  pirates' turn (state 3), so the game is turn-based. Each level has a number of ships to sink;
  each sunk ship is counted (`seafight_ship_sunk` 0x07F9CA) and may bring in more pirates. When the
  count is reached the level is cleared; after **level 8** an all-clear banner shows and the game
  returns to the menu. With no lives left the game is over.

### The player's turn

*(code, bank 1)*

- While the ship waits for input (action [0x16CF] 0 or 8), the D-pad is read as one of **eight
  directions** (Up, Up+Right, Right, Down+Right, Down, Down+Left, Left, Up+Left; a diagonal needs
  both keys held). The direction picks the neighbouring cell and puts the aim marker there
  (`seafight_aim_direction` 0x0B5C87, `seafight_draw_aim_marker` 0x0B5F5A). This is why the D-pad
  alone moved nothing in the runs: it only aims.
- **A with a direction held:** the ship sails to the aimed cell (action 1).
  **A with no direction:** action 3. **B:** sfx 0x57 and action 4, the cannon shot seen in play
  (`seafight_player_action` 0x0B5BEA). What action 3 does (probably staying put for a turn, which
  lets the pirates move, as seen) is *inferred*.
- So to move: hold a direction (the marker shows the target cell), then press A.

## Controls

| Button | Action |
|--------|--------|
| D-pad (hold) | aim at one of the eight neighbouring cells; the marker shows it *(code, 0x0B5C87)*; alone it does not move the ship *(observed)* |
| A | with a direction held: sail to the aimed cell; without: action 3 *(code, 0x0B5BEA)*. In play: a target ring next to the ship, then the pirates move *(observed)* |
| B | fires cannonballs from the ship's sides; pirates move *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

START → play *(observed)*. Level end and game over were not reached in play; in code: START →
player turn ⇄ pirates' turn → level clear (next level) / game over / all clear after level 8 →
menu *(code)*.

## Graphics

*(observed)* A deep-blue sea with a fine grid, animated whirlpools in the corners, small sprite
ships seen from above at an angle; an old-map parchment HUD with brown woodcut lettering.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 113–132 sample starts per 300 frames, 17
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 1-frame wait *(code)*.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `seafight_main` / `seafight_init` | 0x07FBF6 / 0x07FC26 | per-frame handler / set-up on entry |
| `seafight_new_game` | 0x07FDFB | level 1, score 0, lives 2 |
| `seafight_update_state` | 0x07FE61 | state switch (table 0xB7A9) |
| `seafight_setup_level` | 0x072A87 | state 0: level tables, scene |
| `seafight_start_banner` | 0x070709 | state 1: START |
| `seafight_ship_sunk` | 0x07F9CA | count sunk ships; level clear / game over; more pirates |
| `seafight_draw_scene` / `seafight_draw_lives` / `seafight_draw_score` | 0x072C2E / 0x0706A5 / 0x070503 | HUD and scene |
| `seafight_game_over_exit` | 0x0707BB | state 4 → menu |
| `seafight_level_clear` / `seafight_all_clear_exit` | 0x070854 / 0x070905 | states 5 and 6 (after level 8) |
| [0x1600] | RAM | state 0–6 (2 player turn, 3 pirates) |
| [0x16BD] / [0x16BE] / [0x16BF] | RAM | level (1–8) / score / lives (2 at the start) |
| [0x190C] / [0x190D] | RAM | ships sunk / ships to sink this level |
| 0x16CF + 0x42·n | RAM | ship records; the one at 0x16CF is the player's ship ([0x16CF] its action: 0/8 waiting, 1 moving, 3, 4) |
| [0x16C0]–[0x16C5] | RAM | key states Up, Down, Left, Right, A, B |
| [0x16C7] | RAM | aim direction 0–7 |
| `seafight_player_input` | 0x07FEC7 | state 2: D-pad aim, then A/B |
| `seafight_aim_direction` / `seafight_player_action` | 0x0B5C87 / 0x0B5BEA | eight directions; A sail / wait, B fire |
| `seafight_player_ship_update` | 0x0B68CF | game-over check, then the ship's action handlers |

## Open questions

- The role of the whirlpools and of the green-flag ship; what action 3 (A with no direction)
  does. (Answered: hold a direction, then A, to sail *(code)*; the wheels are lives.)
