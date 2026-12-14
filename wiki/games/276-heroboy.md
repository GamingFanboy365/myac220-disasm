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
  directions *(observed)*.
- *(code, bank 3, ninth pass)* **Flying is on A.** Holding A makes the boy fly up (y speed toward
  −6, top at y 0x1D); without A he sinks (toward +6) back to the ground at y 0xC8
  (`heroboy_boy_control` 0x08C395). Left / Right speed him up to 5 / 4 pixels a frame within x
  0x27–0x118 and turn him (`heroboy_boy_left_right` 0x08C2A4). *(observed)* With A held from frame
  300 to 400 (`-c 276`, `MYAC_WATCH=16FD`), the boy's y went from 0xC8 up to 0x1A by frame 378,
  stayed there, and after A was let go sank back to 0xC8 by frame 472. So he reaches the upper
  windows by holding A. How a rescue is scored was not followed.
- *(code, ninth pass)* **Saucers** move left 2 pixels a frame with a bobbing height. Touching one
  (within 0x2C × 0x22 pixels) plays sfx 0xE, costs 1 energy and pushes the boy back; at energy 0
  the game ends (state 605, sfx 4) (`heroboy_update_saucers` 0x08C068). This fits the observed
  star burst and drop of the energy bar.
- The score stayed 00000 in both runs: nobody was rescued.
- *(code, tenth pass)* **Rescues** (`heroboy_rescue_people` 0x08BBEF): the boy in the air
  touching a person at a window carries it; when he lands (y > 0xA9) the person is set down and
  walks off to the left, with sfx 8 and **SCORE + 30**. There are 30 windows over the four
  buildings, and after 1 500 frames of play each building gets two people instead of one
  (`heroboy_count_play_time` 0x08C279). At the energy-out banner the better of SCORE and the best
  score is kept (`heroboy_end_banner` 0x08C5C7).
- **Energy** is drained by the people waiting at windows as well as by saucers: the same routine
  counts it down and ends the game at 0 (state 0x25D, sfx 4) *(code)*. *(observed)* In an idle
  4 000-frame run (`-c 276`, `MYAC_WATCH=1703`) the energy started at 6 and fell to 0 by frame
  3 906: four steps were written from 0x08BC5B in the people routine and two from 0x08C199 in
  `heroboy_update_saucers`. An earlier version of this article had saucers as the only drain.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the boy; a flying pose was seen while directions were held *(observed)*; Left/Right up to 5/4 px a frame *(code, 0x08C2A4)* |
| A | hold to fly up, let go to sink back to the ground *(code, 0x08C395; observed: y 0xC8 → 0x1A while held)* |
| B | no effect determined *(observed)* |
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
| `heroboy_boy_control` / `heroboy_boy_left_right` | 0x08C395 / 0x08C2A4 | A flies up, sinks without A / Left-Right movement |
| `heroboy_update_saucers` / `heroboy_spawn_saucer` | 0x08C068 / 0x08B0D2 | saucers: touch costs 1 energy, energy 0 ends the game / respawn |
| [0x1605] | RAM | state 600–605 |
| [0x16FC] / [0x16FD] / [0x1703] | RAM | boy x / y (0x1D top, 0xC8 ground) / energy |
| [0x160B]–[0x160D] | RAM | the numbers on the result screen |
| `heroboy_rescue_people` | 0x08BBEF | people at windows: drain energy; carried and set down for +30 |
| `heroboy_count_play_time` / `heroboy_end_banner` | 0x08C279 / 0x08C5C7 | two people per building after 1 500 frames / energy-out banner, best score |

## Open questions

- (Answered: holding A flies the boy up; touching a person at a window carries it, and landing
  sets it down for 30 points; the energy falls with every saucer touched and also while people
  wait at windows, and the game ends at 0 *(code; observed energy writes from both)*.)
