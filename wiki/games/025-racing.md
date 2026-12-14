# Racing

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 25 |
| Program ID | 0x43 |
| Flash bank | 4 |
| Menu path | Main menu carousel, entry 18 of 19. No settings screen is shown |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 25` |

A pseudo-3D kart race against computer drivers on a dirt track, with coins and item pick-ups.
Program 0x43 is shared with Run and Fencing.

Code entry points *(code, bank 4)*:

- Start-up copies the catalog number to RAM 0x214F at 0x090E64; getter 0x09211F.
- The dispatcher at 0x08E1E2 (limit 0x14C, table at CPU 0x8194) sends slot 25 to 0x08E232, which
  calls **0x092A6D** and then the frame wait 0x03FFB8 with argument 1 (logic every frame).

## Gameplay

*(observed)*

- Countdown **3, 2, 1**, **GO!** (GO at about frame 210 with `-c 25`). The player's green kart
  starts at the back of the grid; the position shows **1ST** during the countdown and drops at
  once.
- HUD: **Lap 1/2** and a small track outline (minimap) at the top left, the position next to it,
  a race clock **00'00"00** at the top right, a coin counter **00/30** at the bottom left and a
  pink speedometer with a digital readout at the bottom right.
- With A held from frame 450 the kart drove; in a 2 400-frame run it collected 3 of 30 coins, picked
  up items (a blue round item and small "x" markers appeared around the kart), went from 5th to 4th
  and 3rd, and fell back to 5th.
- The clock runs at real time (36 s in about 2 160 frames after GO).
- The second lap and the finish were not reached.

### Rules

*(code, bank 4)*

- **Five places**: the place is drawn with frames 0–4 of sprite 0x1FC (`racing_draw_place`
  0x063658), so the player races four computer karts; this matches the five result rows and the
  observed 5th place.
- **Coins:** the course holds [0x1768] coins (30 in the emulator); each one taken adds 1 to
  [0x1905] (at most 99) with sfx 0x7A.
- **Winning:** 60 frames after the player finishes, the race message is 6 with sfx 0x77 only when
  the place is **1st and all the coins** were taken ([0x1905] ≥ [0x1768]); otherwise message 7
  with sfx 0x78 (`racing_check_finish` 0x05C2C3). Then sub-state 25 and, 40 frames after the
  message, the results (`racing_race_finished` 0x08F9E4).
- **Driving** (`racing_player_input` 0x05B0EC): A accelerates (engine sfx 0x18 once); B brakes by 3
  a frame; Left/Right steer (−16..16) only above speed 7.
- **Pick-ups** by object kind (`racing_player_pickup` 0x08BB7B):

  | Kind | Effect |
  |---|---|
  | 0 | sets [0x177E] (sfx 0x79): the speed drops by 2 a frame |
  | 1 | sets [0x177F] with [0x1780] = 100: the kart stops |
  | 2 | timed effect [0x1786], 480 frames (sfx 0x7B); its effect was not followed |
  | 3 | timed effect [0x1788], 360 frames (sfx 0x7C): +5 speed a frame **unless B is held** |
  | 4 | timed effect [0x178A], 480 frames (sfx 0x7B); its effect was not followed |
  | 5 | a coin |

  The three timed effects cancel each other. While [0x18F1] is above 0 and B is held, sfx 0x79 is
  queued (`racing_queue_boost_sfx` 0x05C61F; that [0x18F1] is a boost store is *inferred*).

## Controls

| Button | Action |
|--------|--------|
| A | accelerate *(observed: the kart moved only after A was held)* |
| Left / Right | steer, only above speed 7 *(code, `racing_player_input` 0x05B0EC; the kart turned during the presses)* |
| B | brake (−3 speed a frame); also cancels the speed-up of pick-up kind 3 *(code)* |
| Up | not determined |

## Settings screen

None.

## Screens and modes

Countdown → race *(observed)*. No results screen was reached in play. In code a results board
with **five rows** follows each race (the player and, by the row count, four computer karts
*(inferred)*); A goes on to the next race, and after the third race (or earlier, by the result) an
end message shows and the game returns to the menu (`racing_results_input` 0x086A16) *(code,
bank 4)*. The exact rule for going on was not decoded.

## Graphics

*(observed)* A brown dirt track in perspective with pink edges, green grass with stripes, trees,
a city skyline and hills on the horizon, and a blue sky with clouds. The karts are sprites seen
from behind. The HUD layout and the pink round speedometer are the same style as Crazy Moto's (bank
6).

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 25`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 157 distinct sprite images (2-bpp 1, 4-bpp 91,
6-bpp 65; most common sizes 16×16 (32), 64×64 (26), 16×32 (16)), 8 layer images and 11 meta-sprites.
The run starts the game directly, so it covers only the screens reached with that input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Music and effects, 110–180 sample starts per 300
frames (most often waves 0x16ABD7, 0x18782D, 0x1458EC, 0x1874C7 and 0x18530D). With the repro
below the counts are 108–179 in every window to frame 2400 (116, 112, 134, 130, 108, 179, 135,
112). An earlier emulator build lost the sound at about frame 1950, when the song looped (also in
Crazy Moto and City Battle); that was the emulator, now fixed ([docs/spu.md](../../docs/spu.md) §7).

Repro: `MYAC_SPU_TRACE=1 myac220emu ROM -c 25 -f 2400 -i C:200:450:2400` and count the
`spu start` lines per 300 frames.

## Unused content

None found yet. Not examined beyond the first lap.

## Notes for ports

- Logic every frame (wait argument 1).
- No settings hand-over.

### Code map

*(code, bank 4; built like Crazy Moto in bank 6)*

| Routine or RAM | Address | Role |
|---|---|---|
| `racing_main` / `racing_init` | 0x092A6D / 0x08973E | per-frame handler / set-up on entry |
| `racing_race_states` | 0x08FA11 | sub-states 5 set-up, 10 intro, 15 count, 20 race, 25 finished |
| `racing_race_setup` / `racing_race_intro` | 0x08F88C / 0x08F8B0 | per-race set-up; one of four palette sets at random |
| `racing_countdown` | 0x08F932 | 3-2-1, one a second |
| `racing_race_frame` | 0x08F9AD | karts, road, opponents, HUD, messages |
| `racing_message_update` | 0x08F711 | race messages |
| `racing_results_states` / `racing_results_blink_rows` | 0x086ADC / 0x08693B | results: five rows, blinking |
| `racing_results_input` / `racing_results_exit` | 0x086A16 / 0x086AB6 | A: next race or the end message; then the menu |
| `racing_update_karts` | 0x05C31D | player's and computer karts' updates |
| `racing_player_input` | 0x05B0EC | A, B, Left/Right; pick-up effects on the speed |
| `racing_kart_touch_objects` / `racing_player_pickup` | 0x08BCC9 / 0x08BB7B | course objects; pick-up kinds 0–5 |
| `racing_record_place` / `racing_check_finish` | 0x05C2A4 / 0x05C2C3 | finishing place; win or lose message |
| `racing_draw_hud_static` / `racing_draw_hud` | 0x0647FB / 0x0649CC | fixed and changing HUD parts |
| `racing_draw_place` | 0x063658 | the place, five frames |
| `racing_tick_counters` | 0x084857 | cyclic counters (periods 2, 3, 4, 6, 10) and frame counter |
| [0x1A43] / [0x19FA] | RAM | race sub-state / race number |
| [0x174D] | RAM | the player's finishing place (0 while racing) |
| [0x1767] / [0x1902] | RAM | laps / lap − 1 |
| [0x1768] / [0x1905] | RAM | coins on the course / coins taken |
| [0x1641] | RAM | frame counter |

## Open questions

- What pick-up kinds 2 and 4 do, and what [0x18F1] stores. (Answered: coins count towards the win
  message, which needs 1st place and all coins; four computer karts.)
- The rule that decides whether the next race follows (perhaps the win message *(inferred)*).
