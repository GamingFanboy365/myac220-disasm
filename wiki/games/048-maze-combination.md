# Maze Combination (MAZE COMBINATION)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 48 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 6 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 48` |

A sliding-block puzzle in front of a desert scene: coloured blocks on a 3 × 3 board are shifted by
arrow buttons around the board until they match a small target picture *(observed)*.

Program 0x21 is shared with 13 other games: [Homeward Journey](031-homeward-journey.md), [Bubble Destroyer](032-bubble-destroyer.md), [Hare Fighter](033-hare-fighter.md), [Balloon Shooting](036-balloon-shooting.md), [Parking Lot](046-parking-lot.md), [Dogs](047-dogs.md), [Precipice](049-precipice.md), [Monkeys](051-monkeys.md), [Minibee](053-minibee.md), [Rolling Box](054-rolling-box.md), [Cartoon Match](055-cartoon-match.md), [Pool Party](243-pool-party.md), [Pirate Landing](255-pirate-landing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 48 at 0x080224 calls **`mazecombination_main` (0x05BC99)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 1: game logic runs every frame (60 times a second).
- The twin case 148 at 0x080232 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- The board is a 3 × 3 grid of red, green and blue blocks with faces, plus empty grey cells. Around it
  sit twelve round arrow buttons, three on each side, each pointing into the board.
- Above the board a small 3 × 3 picture shows the target colours. A counter **00/10** is at top right
  and a "0" at top left.
- A white glove cursor moves with the D-pad and rings the arrow button it is on. After an A press the
  blocks of one row moved and the counter read **01/10**, so A on an arrow pushes that row or column and
  the counter counts moves out of ten *(inferred from one change)*.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the arrow keys to move and A to confirm; the aim is to push all coloured blocks to
  the required places.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove cursor *(observed)* |
| A | push the row/column of the chosen arrow *(observed once)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

Play starts at once *(observed)*. Solving a board and running out of moves were not reached in
play. From the code *(bank 2, `mazecombination_update_blocks` 0x05B101,
`mazecombination_msg_clear_init` 0x077B0A)*:

- The counter is a **move limit**: when the moves [0x161B] exceed the limit [0x161A] the game-over
  message is shown and the game returns to the menu.
- When the board matches the target picture the level is cleared; a bonus proportional to the
  unused moves is counted into the score in steps of 100.
- **17 levels**: after the seventeenth clear a final message ends the game. The puzzle order comes
  from the same 20-entry shuffle as [Parking Lot](046-parking-lot.md) (`mazecombination_shuffle_puzzles`
  0x05BC28).

## Graphics

*(observed)* A photo-like desert background with a sphinx, a pyramid and a mummy case; glossy blocks with cartoon faces; round arrow buttons in several colours.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 48 -f 2400`, no input)* Sample starts per 300 frames: 97, 93, 91, 85, 93, 97, 84, 83;
13 distinct waves; most started: 0x1581C3, 0x138595, 0x150DD1. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1) *(code)*.
- This game and [Parking Lot](046-parking-lot.md) share most of their code (glove, HUD, message
  state, bonus count, shuffle) *(code)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `mazecombination_main` | 0x05BC99 | per-frame handler |
| `mazecombination_shuffle_puzzles` | 0x05BC28 | puzzle order 0x1630[0..19] |
| `mazecombination_level_reset` | 0x05B5DD | cursor, moves, board |
| `mazecombination_read_input` | 0x05BB7B | D-pad glove, A pushes a row/column |
| `mazecombination_glove_stop` | 0x05A4B1 | the D-pad sets the glove's velocity to ±2; this zeroes it when no direction is held (seventh pass) |
| `mazecombination_update_blocks` | 0x05B101 | block moves, match test, move limit |
| `mazecombination_message_state` | 0x077CA7 | state 2 messages |
| [0x1600] / [0x1601] | RAM | state / message sub-state |
| [0x1610] | RAM | level, 0-based (17 levels) |
| [0x1613] / [0x1614] | RAM | score / level bonus |
| [0x161A] / [0x161B] | RAM | move limit / moves used |

## Open questions

- Whether the limit is 10 on every level. (10 is a move limit, and the top-left number is the
  score [0x1613] *(code, `mazecombination_draw_hud` 0x077944)*.)
