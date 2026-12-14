# Beach Volleyball

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 231 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → SPORT, entry 12 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 231` |

A two-on-two volleyball game with cartoon animals on a sandy court in a town square
*(observed)*.

Program 0x41 is shared with 16 other games: Cake Party, Cartoon Puzzle, [Good Fisherman](218-good-fisherman.md), Jumping Eggs, [Motocross](220-motocross.md), [Open Gold Box](221-open-gold-box.md), [Seize Jewelry](222-seize-jewelry.md), Super Brick, X Training, Super Porter, [Gas Station](226-gas-station.md), Super Pizza, [Dodgeball](228-dodgeball.md), [Greedy Girl](229-greedy-girl.md), Panda Labyrinth, [Cake Store](232-cake-store.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 231 at 0x08E4A7 calls **`beachvolleyball_main` (0x05FE83)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 331 at 0x08E4B5 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- **SELECT PLAYER**: four animals (panda, white cat, red cat, pink pig) with a **1P** marker over
  the chosen one; footer "SELECT", "A OK", "B BACK".
- "SET 1", then "READY". HUD: the set number in a box at the top centre; at the bottom a wooden
  bar with each animal's portrait and points, and the two team scores (00 : 00) either side of a
  trophy.
- Teams in the run with the default choice: green cat and red cat on the left, pink pig and panda
  on the right of the net. The red-and-yellow ball is served high and volleyed over the net.
- The left team scored 01 at about frame 1600, 02 at 2100 and 03 by 2600 in the generic run; the
  right team stayed at 00. The end of the set was not reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to hit the ball, and describes pets playing beach
volleyball where the skill is in scoring with good overhead shots.

*(code, bank 4, tenth pass)*

- **Rally scoring**: the side the ball lands on loses the point and the scorer serves; a set is
  won past 14 points, i.e. at 15 (`beachvolleyball_update_ball` 0x05F2B9). A set won while the
  set number is 3 ends the match (in the same routine at 0x05F89B), so a match is probably three
  sets *(inferred)*.
- [0x1616] is the left side's score and [0x1615] the right side's, drawn at x 0x74 and 0xBA
  (`beachvolleyball_draw_scores` 0x05E951).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | change the animal on SELECT PLAYER *(inferred from the footer)*; move in play *(observed)* |
| A | confirm *(observed)*; hit the ball *(from the Denver overview; not isolated)* |
| B | back on SELECT PLAYER *(shown on screen; not tested)* |
| Back | the shared "paused" box *(observed)* |

Which animal is the player's in play was not determined: the 1P marker was on the panda on the
selection screen, but the left team, which won the points, may be the computer's.

## Screens and modes

SELECT PLAYER → SET 1 → READY → rally *(observed)*.

## Graphics

*(observed)* A sand court with a red-and-white striped net post, a street of pastel buildings,
trees and parasols behind, a bright sky; large animal sprites; a wooden score bar.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 122–154 sample starts per 300 frames to frame 2100, then 72
and 7. Most started waves: 0x17A6A3, 0x179D49, 0x18782D.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 4; Gold Miner template)* `beachvolleyball_main` (0x05FE83) is the per-frame handler;
`beachvolleyball_init` (0x05E62D) runs on entry (music 0x10); `beachvolleyball_state_select`
(0x05FC04) is state 0 of [0x1602] (Left/Right move the choice, A starts play, B sets state 2:
probably the SELECT PLAYER screen *(inferred)*); `beachvolleyball_play_frame` (0x05FBC0) is state 1.
The scoring and set rules are in `beachvolleyball_update_ball` (tenth pass, below).

*(code, tenth pass)*

| Routine or RAM | Address | Role |
|---|---|---|
| `beachvolleyball_update_ball` | 0x05F2B9 | landing side loses the point; set at 15; match end after set 3 |
| `beachvolleyball_draw_scores` | 0x05E951 | scores: [0x1616] left, [0x1615] right |

## Open questions

- Which side is 1P? (Answered: a set is won at 15 points, rally scoring; the match ends with
  the third set *(code)*.)
