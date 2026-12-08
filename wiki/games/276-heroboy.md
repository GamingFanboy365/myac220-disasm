# Heroboy (HEROBOY)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 276 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → VENTURE, entry 18 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 276` |

An auto-running side-scroller: a caped boy runs along a street of burning houses with people
trapped at the windows, while green flying saucers float past. Program 0x31 also runs
[Cafeteria](270-cafeteria.md), [Water Rescue](273-water-rescue.md), [IQ Cow](271-iq-cow.md),
[Throw the Coins](285-throw-the-coins.md) and other Mini Games.

Code entry points *(code, bank 3)*: case 276 of the program's main switch, at 0x0B3BE1, calls
**`heroboy_main` (0x08CA60)**, then the frame wait with argument 2 (call at 0x0B3BEA).

## Gameplay

*(observed)*

- HUD: the boy's head and a long blue energy bar at top left; **score: 00000** on a cloud at top
  right.
- The screen scrolls to the right by itself, with or without input; the boy runs on the grass in
  the foreground. The buildings pass in a fixed order: a pink house, a "Hotel", a grey town house
  with a street lamp, a purple apartment block, then the pink house again (seen at about frame
  2 600 in both runs), so the street seems to loop *(inferred)*.
- Fire burns in many windows. Babies and children with "!!!" speech bubbles appear in some windows.
- Green saucer-shaped objects on purple rings drift across. In the scripted run the boy ran into
  one: a yellow star burst, and the energy bar dropped.
- The boy flies with his cape out (horizontal pose) at times; this was seen during held
  directions *(observed)*, but how he reaches the windows was not determined.
- The score stayed 00000 in both runs: nobody was rescued.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the boy; a flying pose was seen while directions were held *(observed)* |
| A, B | no effect determined *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Only the running screen was seen; no start banner, game over or level end in 3 000 frames. In
code the set-up is followed by a blinking banner for 0x55 frames (state 604) before play, and
the game has a result screen with three numbers (state 602) *(code, bank 3)*; the layout of each
run is random (`heroboy_setup_level` 0x08B10D).

## Graphics

*(observed)* A bright cartoon town against a blue city skyline, with detailed houses (brick,
timber and plaster), animated flames, a grassy verge with flowers and white picket fences.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 105–115 sample starts per 500 frames, the same in both
runs. With the emulator build that fixes the song-loop timing, a 2 700-frame run with no input
started 62–74 samples per 300 frames from start to end, with no gap *(observed)*. Earlier builds
stopped all sound partway through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- The scroll runs without input *(observed)*.

### Code map

*(code, bank 3; Gold Miner template)*

| Routine or RAM | Address | Role |
|---|---|---|
| `heroboy_main` / `heroboy_init` | 0x08CA60 / 0x08AE70 | per-frame handler / set-up on entry (music 6) |
| `heroboy_setup_level` | 0x08B10D | state 600: random layout, two 0x200-wide TEXT maps |
| `heroboy_state_ready` | 0x08C589 | state 604: blinking banner for 0x55 frames |
| `heroboy_state_play` | 0x08C552 | state 601: scroll, updates, drawing (0x08B9A3) |
| `heroboy_draw_result` | 0x08C6AD | state 602: result screen with three numbers |
| `heroboy_handle_fade_request` | 0x08AE07 | fade request in [0x1602] |
| [0x1605] | RAM | state 600–605 |
| [0x160B]–[0x160D] | RAM | the numbers on the result screen |

## Open questions

- How a rescue is made (fly to a window and press a button?), what it scores, and what ends the
  game (energy bar empty?).
