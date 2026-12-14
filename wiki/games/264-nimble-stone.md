# Nimble Stone (NIMBLE STONE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 264 |
| Program ID | 0x22 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 23 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 264` |

A precision maze game: a small green square must cross a chequered corridor in which red dots move back
and forth, from a grey start zone to a grey goal zone, with a death counter *(observed)*. The set-up
resembles Stephen Critoph's Flash game The World's Hardest Game (2007), where a red square steers past
moving blue dots and the deaths are counted on screen (checked with a web search:
[Wikipedia, "The World's Hardest Game"](https://en.wikipedia.org/wiki/The_World%27s_Hardest_Game));
no link between the two was checked.

Program 0x22 is shared with 7 other games: [Chess](233-chess.md), [Eat Bean](234-eat-bean.md), [Tanks PK](262-tanks-pk.md), [Palace Guardian](263-palace-guardian.md), [Space Sword](265-space-sword.md), [Bombman](266-bombman.md), [Save The Fallen](267-save-the-fallen.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 264 at 0x080417 calls **`nimblestone_main` (0x085FC8)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 364 at 0x080425 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1". HUD: **LEVEL 1** (top left), **DEATHS 000** (top right).
- The corridor between the start zone (left) and the goal zone (right) holds four red dots moving in
  fixed paths.
- Down moved the square down within the start zone; Right held for 80 frames did not move it, because a
  wall stands to its right at that height *(inferred from the picture)*. No death and no crossing
  happened in the scripted runs.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to replay; the aim is to avoid the obstacles and reach the end.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the square *(observed for Down)* |
| A | replay, per the Denver list; no effect seen *(observed)*. The play-state input routine reads only the D-pad *(code, `nimblestone_play_input` 0x085938)* |
| B | no effect seen *(observed)*; not read in play *(code)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

LEVEL 1 → play *(observed)*. Level clear was not reached.

In code the state [0x1600] is 0 level set-up, 1 LEVEL banner (blinks three times), 2 play, 4 level
clear (next level, fade-out, back to 0) and 5 all clear (message, then back to the menu); state 3
does nothing. No game-over state exists, so deaths only count up *(code, bank 2,
`nimblestone_run_state` 0x08605B)*.

### Rules

*(code, bank 2)*

- **8 levels.** Every per-level routine (backgrounds, coins, dots, walls, goal) is a switch on the
  level [0x1602] with eight cases, and `nimblestone_check_goal` (0x06D5F0) gives state 5 (all
  clear) after level index 7.
- The square moves 2 px per frame in each held direction; a move into a wall is undone
  (`nimblestone_move_player` 0x0859FB, `nimblestone_walls` 0x06CB9D).
- **Coins.** A level has up to three coins (sprite 0x24); touching one takes it with sfx 0x3B
  (`nimblestone_take_coins` 0x06D530). The goal zone only counts once every coin is taken
  ([0x178B] = 0).
- **Dots.** A dot within 16 px of the square hits it (`nimblestone_dots_vs_player` 0x06D6B7); the
  square fades for 10 frames, sfx 0x18, DEATHS + 1 (at most 998), and it goes back to the
  checkpoint with the coins reset (`nimblestone_draw_player` 0x06CAEC, `nimblestone_respawn`
  0x06D388). Dots run back and forth (level 1) or on circles (levels 3 and 4), among other paths.
- **Checkpoints.** On levels 4, 5 and 7 reaching a safe zone in the middle moves the checkpoint
  there (`nimblestone_checkpoints` 0x06D485). Elsewhere the checkpoint is the start.

## Graphics

*(observed)* Seen from above: a corridor of rose-and-brown chequer tiles with raised red walls, grey tiled zones at each end, a wooden border.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 264 -f 2400`, no input)* Sample starts per 300 frames: 44, 44, 40, 45, 45, 48, 45, 48;
12 distinct waves; most started: 0x150DD1, 0x12C713, 0x151053. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `nimblestone_main` | 0x085FC8 | per-frame handler |
| `nimblestone_run_state` | 0x08605B | switch on the state |
| `nimblestone_level_banner` | 0x07E7F1 | state 1 |
| `nimblestone_play_input` | 0x085938 | state 2: D-pad, move, collision, draw |
| `nimblestone_level_clear` | 0x07E88E | state 4 |
| `nimblestone_msg_all_clear_then_exit` | 0x07E902 | state 5 |
| [0x1600] | RAM | state 0–5 |
| [0x1601] | RAM | frame counter |
| [0x1602] | RAM | level, 0-based |
| [0x1606]–[0x1609] | RAM | D-pad states (1 pressed, 2 held) |
| `nimblestone_level_setup` | 0x084D5B | state 0: background, labels, coins, dots, square |
| `nimblestone_update_player` | 0x06CB5F | walls, respawn, checkpoints, coins, goal, dots |
| `nimblestone_check_goal` | 0x06D5F0 | goal zone → state 4, after level 8 state 5 |
| `nimblestone_dots_setup` / `nimblestone_move_dots` | 0x058AE8 / 0x059491 | per-level dots |
| [0x1781] | RAM | square state (0 alive, 1 hit, 2 back to the checkpoint) |
| [0x1784]/[0x1785], [0x1788]/[0x1789] | RAM | square x/y, checkpoint |
| [0x178B] / [0x178C] | RAM | coins still to take / deaths |

## Open questions

- Which levels have coins and what the dots of levels 2 and 5–8 do; no level after the first has
  been seen in the emulator. (Answered: 8 levels; state 5 follows the goal of level 8. The death
  counter cannot end the game: there is no game-over state *(code)*.)
