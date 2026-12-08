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

## Open questions

- Number of levels (where state 5 is chosen was not traced). The death counter cannot end the
  game: there is no game-over state *(code)*.
