# Balloon Boy

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 70 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → ACTION, entry 5 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 70` |

A balloon flying game: a boy hangs from a bunch of coloured balloons over the sea, collects
coins and dodges or pops the balloons of teddy bears that float up from a pump *(observed)*.

Program 0x42 is shared with 10 other games: [Swim](024-swim.md), [Crazy Fighter](071-crazy-fighter.md), Build Road, Castle Smasher, Escape The Trap, [Jumping Boy](075-jumping-boy.md), [Motorboat](076-motorboat.md), Puzzle Connection, [Rescue Pets](078-rescue-pets.md), Transmover. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 70 at 0x08E25F calls **`balloonboy_main` (0x04A1E1)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 1: game logic runs every frame.
- The twin case 170 at 0x08E26D runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1". HUD: the boy's head with **×03** lives at the top left, **SCORE 00000** in the
  middle and a coin counter **00/30** at the top right.
- Two brick platforms stand in the water, one at each side. The boy starts on the right one. On
  the left one a hand pump inflates a balloon, and a yellow teddy bear floats up holding it.
- Coins hang in the air in rows.
- Releasing A lets the boy sink. If he reaches the water he loses a life (×03 → ×02 at about
  frame 432 in one run) and a new boy floats down from the top.
- The score rose to 200 at about frame 1400 when a bear disappeared, and to 300 later, so
  removing a bear is worth points (100 each, *inferred* from the steps). How the bears were
  removed was not seen clearly.
- No coins were collected in the scripted runs; the coin target **30** is probably the level
  goal *(inferred from the counter)*.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) describes picking up all the coins in a scene to go on, avoiding obstacles, and
treading on the little monsters' balloons to burst them.

## Controls

| Button | Action |
|--------|--------|
| A (held) | rise *(observed: holding A from frame 420 to 520 lifted the boy from the platform to the top)* |
| A (tapped every 10 frames) | not enough to stay up: the boy sank into the water *(observed)* |
| Left / Right | move sideways *(inferred; the boy drifted while they were held but this was not measured)* |
| Up | no lift *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → play *(observed)*. Level clear and game over were not reached in play. In code: LEVEL n
→ play → level clear → next level, with **4 levels** and a final banner after the fourth; when
the lives run out (0x04AEC1) a GAME OVER banner shows and the game returns to the menu *(code,
bank 4)*.

## Graphics

*(observed)* A bright sky with clouds over green hills and a sea at the bottom, two large pink
balloons as background decoration, brick-and-tile platforms; small sprites for the boy, bears,
coins and the pump.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 116–161 sample starts per 300 frames to frame 2400. Most
started waves: 0x176729, 0x176209, 0x18DE2D.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1).
- Lift depends on how long A is held, not on how often it is pressed.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `balloonboy_main` / `balloonboy_init` | 0x04A1E1 / 0x04A247 | per-frame handler / set-up on entry (music 0x12) |
| `balloonboy_load_level` | 0x04A2BC | state 0: scrolling maps, level variables |
| `balloonboy_level_intro` | 0x04A723 | state 1: LEVEL n banner, 0xB4 frames |
| `balloonboy_state_play` | 0x04A417 | state 2: play-field updates |
| `balloonboy_state_level_clear` | 0x04A44C | state 3: next level, or state 4 after level 4 |
| `balloonboy_state_game_complete` / `balloonboy_state_game_over` | 0x04A63A / 0x04A6AB | states 4 and 5 → menu |
| [0x1601] / [0x1600] | RAM | state / frames in the state |
| [0x1602] / [0x1606] | RAM | level (4 levels) / lives |

## Open questions

- Exactly how bears are defeated (landing on their balloon from above?).
- Is collecting the 30 coins what clears a level (the code has the level-clear state, but its
  trigger was not traced)?
