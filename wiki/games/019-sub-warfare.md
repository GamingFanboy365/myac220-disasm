# Sub Warfare (SUB WARFARE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 19 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | Mini Game → TABLE, entry 2 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 19` |

A depth-charge game: the player's ship sails on the surface and drops charges on submarines that pass
below; the submarines shoot back upward *(observed)*.

Program 0x03 is shared with 9 other games: [Baseball](011-baseball.md), [Super Memory](016-super-memory.md), [Bowling](021-bowling.md), [Table Tennis](022-table-tennis.md), [Color Stone](026-color-stone.md), [Darts](027-darts.md), [Basketball](028-basketball.md), [Gobang](035-gobang.md), [Up Stairs](037-up-stairs.md). In bank 0 the menu's own main loop
(0x0A1576) dispatches the menu and all of these games by screen number *(code)*.

Code entry points *(code, bank 0)*:

- The menu's screen dispatcher (table 0x8194, [docs/menu.md](../../docs/menu.md)) sends screen 19 to
  0x0A1733, which calls **`subwarfare_main` (0x03E868)**, then `menu_draw_battery`, sets 0x1FEE
  (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0A6E50) with
  argument 2 (call at 0x0A173C): game logic runs every second frame (30 times a second).
- Screen 119 (the twin) points to 0x0A1741, which runs no game; it copies the return screen
  [0x215B] to [0x2150] and calls `exit_to_catalog`.

## Gameplay

*(observed)*

- "LEVEL 01" banner, then play. HUD: **AMMO** with three charge icons (top left), **SCORE 000000**
  (top right), a ship icon with **×02** (bottom left, spare ships).
- Grey and yellow submarines cross at several depths. Small objects rise from them toward the ship.
- After the first A and B presses a charge sank from the ship and AMMO fell from three icons to two; it
  was back to three later, so charges recharge over time *(inferred)*.
- A sunk submarine gave 100 points (SCORE 000100 by frame 820, 000200 by frame 1 300 in the scripted run).
- The ship was hit twice in 1 500 frames: ×02 → ×01 (about frame 560) → ×00 (about frame 1 300). The
  run ended before a game over.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the arrow keys to move the ship, A for a charge to the left and B for one to the right.

### Rules *(code, bank 0, tenth pass)*

- **16 levels.** Each has a points goal, set in `subwarfare_load_screen` (0x03997B): 2 000, 4 000,
  7 000, 10 000, 14 000, 20 000, 26 000, 34 000, 42 000, 52 000 … as shown on screen (the score
  word [0x1636] is shown times ten). Reaching the goal ends the level
  (`subwarfare_update_explosions` 0x03CBA5).
- **Scoring**: a sunk submarine is 100 on screen *(code; agrees with the observed SCORE)*, the
  boss 500. Every 5 000 points gives a spare ship, with sfx 0xBD (0x03CBA5).
- **Boss**: on every fourth level the goal brings a warning and then one large boss submarine
  that must be sunk to end the level (`subwarfare_update_subs` 0x03A31D,
  `subwarfare_spawn_boss` 0x03A091).
- **Items**: a sunk submarine can release an item that rises; catching it with the ship
  (`subwarfare_collect_item` 0x03C972) gives one of: a bomb that sinks every submarine on screen;
  +1 to a counter [0x1634] (up to 4; its use was not traced); a time stop; +500 points; a palette
  change for 450 frames; three more charges.
- **End**: losing a ship with none spare gives GAME OVER and returns to the catalog; after level
  16 a congratulation message, then the catalog (`subwarfare_round_over` 0x03E60C,
  `subwarfare_end_message` 0x03E34B).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the ship *(observed)* |
| A / B | drop a depth charge *(observed: AMMO went down)*; left/right side per the Denver list, not isolated here |
| Up / Down | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

LEVEL 01 → play *(observed)*. Level end and game over were not reached in the emulator; in the
code a reached goal shows an end message and the next LEVEL banner, a game over shows GAME OVER,
and after level 16 a congratulation; the last two return to the catalog *(code; see Rules)*.

## Graphics

*(observed)* Side view: sky with clouds, blue sea in bands of depth, coral seabed; explosion sprite on a hit.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 19 -f 2400`, no input)* Sample starts per 300 frames: 96, 106, 95, 113, 97, 102, 94, 94;
17 distinct waves; most started: 0x16D30E, 0x1914B4, 0x1968AA. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `subwarfare_main` | 0x03E868 | per-frame handler (screen 19) |
| `subwarfare_init` | 0x03E807 | system_init |
| `subwarfare_reset_vars` | 0x0397EB | start values of 0x1600–0x1639, called on the first frame and again from a later state (a restart *(inferred)*) |
| `subwarfare_wave_scroll` | 0x03E703 | ripples the water rows with per-line horizontal offsets *(code; observed by the eighth naming pass: patched out, the water rows differ)* |
| `subwarfare_load_screen` | 0x03997B | state 0: screen set-up and the level goal |
| `subwarfare_update_explosions` | 0x03CBA5 | sinking scores, spare ship every 5 000, goal reached |
| `subwarfare_update_subs` / `subwarfare_spawn_boss` | 0x03A31D / 0x03A091 | waves, boss warning and boss |
| `subwarfare_collect_item` | 0x03C972 | the six item effects |
| `subwarfare_round_over` / `subwarfare_end_message` | 0x03E60C / 0x03E34B | next level, respawn or GAME OVER / end messages, exit after a game over or level 16 |
| [0x1601] / [0x1636] / [0x1637] / [0x1635] | RAM | level 1–16 / score (÷10) / level goal / spare ships |

## Open questions

- (Answered: a level ends at its points goal, with a boss first on every fourth level; the
  explosion code adds the same 100 for every ordinary submarine, so depth does not change the
  score *(code, `subwarfare_update_explosions` 0x03CBA5)*.)
- Which side do A and B drop on?
