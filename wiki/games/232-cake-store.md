# Cake Store (CAKE STORE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 232 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → VENTURE, entry 12 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 232` |

A bakery time-management game: animal customers queue at the counter, each with a picture of the
bread it wants, and a shop girl serves them from three ovens. Program 0x41 also runs
[Good Fisherman](218-good-fisherman.md), [Open Gold Box](221-open-gold-box.md),
[Gas Station](226-gas-station.md), [Cake Party](215-cake-party.md),
[Super Porter](225-super-porter.md), the hidden [Gold Miner](217-gold-miner.md) and other Mini
Games.

Code entry points *(code, bank 4)*: case 232 of the program's main switch, at 0x08E4BD, calls
**`cakestore_main` (0x05E578)**, then the frame wait with argument 2 (call at 0x08E4C6).

## Gameplay

*(observed)*

- "GO!" in red, then play. HUD along the bottom: a coin count (**0000**), a red face with
  **00/10**, and a blue stopwatch counting **up** from 00:00.
- The shop: a door marked "OPEN" and a "Welcome" sign at top left, three ovens along the top wall
  (one each for a long loaf, a round loaf and a sliced loaf) above a row of trays, a long counter
  with five plates at the bottom, and a "Dustbin" at bottom right. A blonde shop girl in an apron
  stands in the middle.
- Customers (a white rabbit, a bear in a blue jacket, more rabbits) come in at the left and line up
  one above the other, each with a speech box showing a bread and a smiley face over the head. The
  faces change from happy to unhappy as they wait. Three were queuing by frame 2 300.
- A white glove pointer moves with the D-pad. A presses over the ovens, trays and plates did not
  start any visible action in the runs, so no customer was served and the counters stayed at 0.
- The stopwatch ran at real time (00:45 at frame 2 875).
- 00/10 is probably the count of customers lost out of an allowed ten *(inferred from the red
  face)*.

*(code, bank 4, tenth pass)*

- The HUD counter [0x1610] is capped at 99 (`cakestore_split_counter` 0x05C978). Baking moves a
  stage on every 0x12C frames in six machine slots (`cakestore_update_machines` 0x05D807).
  Customers queue in three lanes (`cakestore_update_customers` 0x05E0A8). The clock counts up one
  second every 30 frames (`cakestore_count_time` 0x05E406).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove pointer *(observed)* |
| A | probably "use" the item under the pointer *(inferred; no effect was seen)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

GO! → play *(observed)*. No end-of-day, failure or level screen was reached.

## Graphics

*(observed)* A pixel-art bakery seen from above at an angle: purple brick wall, red ovens with
bread pictures, striped grey floor, wooden side counter where the customers queue, and round
coloured HUD badges.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 100–110 sample starts per 500 frames, the same in the
scripted and the idle run, so the inputs used caused no sound. With the emulator build that fixes
the song-loop timing, a 2 700-frame run with no input started 60–69 samples per 300 frames from
start to end, with no gap *(observed)*. Earlier builds stopped all sound partway through this game
(an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- The clock counts up, unlike most of the other timed Mini Games *(observed)*.

### Code map

*(code, bank 4; Gold Miner template)* `cakestore_main` (0x05E578) is the per-frame handler;
`cakestore_init` (0x05C6BA) runs on entry (music 0x11); `cakestore_play_frame` (0x05E549) is state
0 of [0x1602]; `cakestore_handle_fade_request` (0x05C651) runs fades from [0x1601]. The baking,
customer and clock routines have not been named.

*(code, tenth pass)*

| Routine or RAM | Address | Role |
|---|---|---|
| `cakestore_split_counter` / `cakestore_update_machines` / `cakestore_update_customers` / `cakestore_count_time` | 0x05C978 / 0x05D807 / 0x05E0A8 / 0x05E406 | HUD counter (≤ 99) / six baking slots / three lanes / clock |

## Open questions

- How bread is baked, picked up and handed over; what each sale pays; when the day ends.
- What does the 00/10 counter measure?
