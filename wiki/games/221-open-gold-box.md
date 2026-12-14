# Open Gold Box (OPEN GOLD BOX)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 221 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → VENTURE, entry 10 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 221` |

A four-player chest-opening game (one human, three computer players) with a Stone Age theme.
The rules were not worked out. Program 0x41 also runs [Good Fisherman](218-good-fisherman.md),
[Gas Station](226-gas-station.md), [Cake Store](232-cake-store.md),
[Cake Party](215-cake-party.md), [Super Porter](225-super-porter.md), the hidden
[Gold Miner](217-gold-miner.md) and other Mini Games.

Code entry points *(code, bank 4)*: case 221 of the program's main switch, at 0x08E3CB, calls
**`opengoldbox_main` (0x073BA5)**, then the frame wait with argument 2 (call at 0x08E3D4).

## Gameplay

*(observed)*

- **SELECT PLAYER**: four cave children in a wooden frame (red hair, orange, green, brown), the
  chosen one circled in pink and marked "P1". A confirms.
- Then "LEVEL 1" scrolls across and "START" appears. Eight closed treasure chests stand in two rows
  of four. Along the bottom stand the four children, labelled **P1**, **COM 1**, **COM 2** and
  **COM 3**, each above a stone score box showing 000.
- A white glove pointer sweeps left and right across the screen by itself. Up and Down moved it
  to a higher or lower line, where it went on sweeping.
- A and B presses did not open a chest in any run, and no score changed in 3 000 frames. The
  computer players did nothing visible either.

How a chest is opened, what is inside, and how the computer players take turns were not
determined.

*(code, bank 4, tenth pass)*

- **Chest contents** (`opengoldbox_open_chest` 0x0730D6): 0 a trap (sfx 0x20), 1 −20 points,
  2 +10, 3 +50, 4 +100.
- **Turns** (`opengoldbox_turn` 0x073549): the player picks a chest with the pointer, a COM player
  picks rand(count); the hand then moves to the chest and opens it, and the next player follows.
  Five rounds, with 8, 12, … chests (`opengoldbox_set_round_layout` 0x072921).
- The D-pad sets the pointer's speed to ±5 and it keeps moving to the field's edge
  (`opengoldbox_pointer_input` 0x07330F), which is probably the sweep seen *(inferred)*. Which key
  opens a chest was not traced.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | choose a character on SELECT PLAYER *(observed)* |
| A | confirm the character *(observed)*; in play no effect seen |
| Up / Down | move the sweeping pointer's line up or down *(observed)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

SELECT PLAYER → LEVEL 1 → START → play *(observed)*. No result screen was reached.

## Graphics

*(observed)* A jungle clearing framed by grey stone blocks and ferns; wooden chests with gold
locks; chibi cave children with bones in their hair; dark stone score boxes with green digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 140–155 sample starts per 500 frames, the same with and
without input. With the emulator build that fixes the song-loop timing, a 2 700-frame run with no
input started 83–103 samples per 300 frames from start to end, with no gap *(observed)*. Earlier
builds stopped all sound partway through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- The pointer moves without input *(observed)*.

### Code map

*(code, bank 4; Gold Miner template)*

| Routine or RAM | Address | Role |
|---|---|---|
| `opengoldbox_main` / `opengoldbox_init` | 0x073BA5 / 0x072824 | per-frame handler / set-up on entry (music 6) |
| `opengoldbox_state_select` | 0x0736F5 | state 0: Left/Right choose, A → play, B → state 2 |
| `opengoldbox_play_frame` | 0x0736DE | state 1: per-frame game routines |
| `opengoldbox_handle_fade_request` | 0x072AF0 | fade request in [0x1600] |
| [0x1601] | RAM | state 0–2 |
| `opengoldbox_open_chest` / `opengoldbox_turn` | 0x0730D6 / 0x073549 | chest contents / a player's turn (COM: rand) |
| `opengoldbox_set_round_layout` / `opengoldbox_pointer_input` | 0x072921 / 0x07330F | five rounds of 8, 12, … chests / D-pad speed ±5 |

## Open questions

- The basic rule: what opens a chest (timing of A against the sweep, or something else)?
- (Answered: chests hold a trap, −20, +10, +50 or +100; players take turns, COM players at
  random *(code)*.)
