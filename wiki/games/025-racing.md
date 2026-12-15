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

- **Four races** ([0x19FA] = 0–3). `racing_course_setup` (0x089233) picks the course, its length,
  palettes and minimap by the race: **laps 2, 3, 3, 3** and **coins 30, 35, 40, 42**. *(observed:
  with `MYAC_POKE="19FA=3@1-40"` the race started with **Lap 1/3** and **00/42**; a normal start
  shows Lap 1/2 and 00/30.)*
- **Five places**: five kart records of 0x22 words from 0x18E9; kart 0 is the player, so the player
  races four computer karts. The place is 1 + the number of computer karts ahead (more laps, or
  further on the same lap; `racing_cpu_count_ahead` 0x05BFBB) and is drawn with frames 0–4 of sprite
  0x1FC (`racing_draw_place` 0x063658). The grid (`racing_karts_init` 0x089002) puts karts 0–4 at
  x 0, −120, 120, −100, 140 and depth 2, 2, 2, −20, −40, which fits the observed start behind
  the field. Each computer kart gets one of several driving kinds (`racing_pick_cpu_kinds`
  0x088F43; kinds 1–6 by table 0xC9BC): some keep a fixed speed, some follow the player's speed,
  and computer karts steer away from items of kinds 2–4 (`racing_cpu_avoid_items` 0x05B8F1).
- **Coins:** the course holds [0x1768] coins; each one taken adds 1 to [0x1905] (at most 99) with
  sfx 0x7A. Computer karts take coins too (`racing_kart_take_object` 0x08BC8B), but the results
  board then sets each computer kart's coins to the course's coins + rand(10)
  (`racing_results_cpu_coins` 0x0869A5), so the computer coin counts shown there are made up.
- **Driving** (`racing_player_input` 0x05B0EC): A accelerates (engine sfx 0x18 once); B brakes by 3
  a frame, and while the kart is moving B also plays the skid sfx 0x79 (`racing_queue_brake_sfx`
  0x05C61F; [0x18F1] is the player's kart speed, the value the speedometer shows); Left/Right steer
  (−16..16) only above speed 7, and holding Left or Right in a bend costs 1 speed a frame
  (0x05B4C4).
- **Acceleration** *(eleventh pass)*: with A held the speed rises by 1 a frame up to 0x7F, then
  only on 2 of 3 frames up to 0xC3, 3 of 4 up to 0xE3, 5 of 6 up to 0xFF and every frame above,
  up to the top speed; while steering it rises only on 2 of 3 frames at any speed
  (`racing_player_accelerate` 0x05AF68, the frame flags [0x1643] / [0x1644] / [0x1645]) *(code;
  observed with `MYAC_WATCH=18F1`, A held from frame 450: 0x80 at frame 577, 0x90 at 601, 0xC4 at
  679, 0xD0 at 695, 0xE4 at 722, 0xF0 at 736, 0x100 at 755, 0x110 at 771 and the top 0x118 at
  779)*. (A naming-pass note gave +9 a frame; the code adds 1 to record word +8, and the watch
  agrees.) Bends push the kart sideways by its speed (0x05B5CD). The top speed is 0x118
  (0x140 with the turbo; `racing_set_top_speed` 0x05ABE0).
- **Off the road and crashes:** beyond x ±253 the kart is off the road and loses 3–4 speed a frame
  with sfx 0x7D (`racing_offroad_slowdown` 0x05B441). Beyond ±303, or on hitting a scenery object,
  the kart **crashes** ([0x177A] = 1, speed 0; `racing_player_check_crash` 0x05B525): it blinks,
  then is put back on the road (`racing_player_crash_reset` 0x05C05C). Touching a computer kart
  either pushes both apart and stops the slower one, or knocks the other kart into a spin (sfx
  0x1A; `racing_player_hit_karts` 0x05B2F0).
- **Curve warning:** within 200 of the end of a road segment a warning sign is shown in the middle
  of the screen for the next bend, its colour by how sharp the bend is (three steps), with the
  direction from the course data (`racing_road_warn_next_curve` 0x08DE83,
  `racing_draw_curve_warning` 0x06469F).
- **Pick-ups** by object kind (`racing_player_pickup` 0x08BB7B and the effect updates at
  0x087A5A–0x087CBF):

  | Kind | Effect |
  |---|---|
  | 0 | **skid**: [0x177E] (sfx 0x79), the speed drops by 2 a frame and the kart swings from side to side; at the end it counts as a crash ([0x177A]) |
  | 1 | **stop**: [0x177F], the kart stands for 100 frames ([0x1780]) |
  | 2 | **protection** [0x1786], 480 frames (sfx 0x7B) |
  | 3 | **turbo** [0x1788], 360 frames (sfx 0x7C): top speed 0x140 instead of 0x118 and +5 speed a frame **unless B is held**; a flame is drawn behind the kart |
  | 4 | **shield** [0x178A], 480 frames (sfx 0x7B): a shield bubble is drawn round the kart |
  | 5 | a coin |

  Kinds 2, 3 and 4 cancel each other. While protection or the shield runs, kinds 0 and 1 are
  ignored (0x08BB82–0x08BBA2) and leaving the road past ±303 does not crash the kart (0x05B525).
  The first item comes after a distance of 800, then one every 100–599 (`racing_item_spawn_tick`
  0x08BA9A).
- **Winning a race:** 60 frames after the player finishes, the race message is 6 with sfx 0x77 only
  when the place is **1st and all the coins** were taken ([0x1905] ≥ [0x1768]); otherwise message 7
  with sfx 0x78 (`racing_check_finish` 0x05C2C3). Then sub-state 25 and, 40 frames after the
  message, the results (`racing_race_finished` 0x08F9E4).
- **Going on:** the results board shows "go on" (sprite 0x222 frame 0) only with **1st place, all
  coins and race 0–2**; otherwise frame 1 and [0x1761] = 1, and A then ends the game
  (`racing_results_draw` 0x086867, `racing_results_input` 0x086A16). So the next race follows only
  a win, and the fourth race is the last *(code)*.

## Controls

| Button | Action |
|--------|--------|
| A | accelerate *(observed: the kart moved only after A was held)* |
| Left / Right | steer, only above speed 7 *(code, `racing_player_input` 0x05B0EC; the kart turned during the presses)* |
| B | brake (−3 speed a frame, skid sound 0x79 while moving); also cancels the speed-up of the turbo, pick-up kind 3 *(code)* |
| Up | not determined |

## Settings screen

None.

## Screens and modes

Countdown → race *(observed)*. No results screen was reached in play. In code a results board
with **five rows** (place, kart, coins / course coins, time; `racing_results_draw_row` 0x0862BF)
follows each race. After a win (1st place and all coins) in races 1–3, A starts the next race;
after any other result, or after the fourth race, A shows the end message and the game returns to
the menu (`racing_results_draw` 0x086867, `racing_results_input` 0x086A16,
`racing_results_exit` 0x086AB6) *(code, bank 4)*.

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

Three per-player values that nothing uses, and a grade that is always 4 *(code, eleventh pass)*:
see [Games: unused content](../unused-content-games.md#racing-three-stats-and-a-grade-nobody-reads-bank-4).
Otherwise not examined beyond the first lap.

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
| `racing_course_setup` | 0x089233 | by race 0–3: course, length, minimap, laps 2/3/3/3, coins 30/35/40/42 |
| `racing_karts_init` / `racing_pick_cpu_kinds` | 0x089002 / 0x088F43 | grid positions; computer driving kinds |
| `racing_countdown` | 0x08F932 | 3-2-1, one a second |
| `racing_race_frame` | 0x08F9AD | karts, road, opponents, HUD, messages |
| `racing_message_update` | 0x08F711 | race messages |
| `racing_results_states` / `racing_results_blink_rows` | 0x086ADC / 0x08693B | results: five rows, blinking |
| `racing_results_draw` / `racing_results_cpu_coins` | 0x086867 / 0x0869A5 | go-on rule; computer coins = course coins + rand(10) |
| `racing_results_input` / `racing_results_exit` | 0x086A16 / 0x086AB6 | A: next race or the end message; then the menu |
| `racing_update_karts` | 0x05C31D | player's and computer karts' updates |
| `racing_player_input` | 0x05B0EC | A, B, Left/Right; pick-up effects on the speed |
| `racing_queue_brake_sfx` | 0x05C61F | skid sfx 0x79 while B is held and the kart moves (was named `racing_queue_boost_sfx`) |
| `racing_offroad_slowdown` / `racing_player_check_crash` | 0x05B441 / 0x05B525 | off the road beyond ±253; crash beyond ±303 or on scenery |
| `racing_player_hit_karts` | 0x05B2F0 | bumps and spins against computer karts |
| `racing_cpu_drive` / `racing_cpu_count_ahead` | 0x05B89A / 0x05BFBB | computer driving by kind; karts ahead of the player (the place) |
| `racing_road_warn_next_curve` / `racing_draw_curve_warning` | 0x08DE83 / 0x06469F | warning sign for the next bend |
| `racing_item_spawn_tick` | 0x08BA9A | next item after 100–599 |
| `racing_kart_touch_objects` / `racing_player_pickup` | 0x08BCC9 / 0x08BB7B | course objects; pick-up kinds 0–5 |
| `racing_player_anim_skid` / `racing_player_anim_item_stop` | 0x087A5A / 0x087B1A | pick-ups 0 (skid) and 1 (stop) |
| `racing_protect_update` / `racing_turbo_update` / `racing_shield_update` | 0x087C24 / 0x087C39 / 0x087CBF | timers of pick-ups 2, 3 and 4 |
| `racing_record_place` / `racing_check_finish` | 0x05C2A4 / 0x05C2C3 | finishing place; win or lose message |
| `racing_draw_hud_static` / `racing_draw_hud` | 0x0647FB / 0x0649CC | fixed and changing HUD parts |
| `racing_draw_place` | 0x063658 | the place, five frames |
| `racing_tick_counters` | 0x084857 | cyclic counters (periods 2, 3, 4, 6, 10) and frame counter |
| [0x1A43] / [0x19FA] | RAM | race sub-state / race number (0–3) |
| 0x18E9 | RAM | five kart records of 0x22 words (kart 0 the player; [0x18F1] its speed, [0x18EB] its x) |
| [0x177A] / [0x177C] | RAM | crashed / computer karts ahead (place − 1) |
| [0x177E] / [0x177F] / [0x1786] / [0x1788] / [0x178A] | RAM | skid / stop / protection / turbo / shield |
| [0x174D] | RAM | the player's finishing place (0 while racing) |
| [0x1767] / [0x1902] | RAM | laps / lap − 1 |
| [0x1768] / [0x1905] | RAM | coins on the course / coins taken |
| [0x1641] | RAM | frame counter |
| `racing_player_accelerate` | 0x05AF68 | A: speed + 1 a frame, thinned above 0x7F, 0xC3 and 0xE3 |
| `racing_stat_add` / `racing_player_grade` | 0x05ABF1 / 0x0874EF | unused stats 0x1770–0x1772 (0–9) / grade [0x1777] forced to 4 (unused content) |

## Open questions

- Pick-up kinds 2 (protection) and 4 (shield) have the same effect in code apart from the shield
  bubble sprite; whether kind 2 shows anything else was not checked in play.
- The item kinds on the course are picked by the race number (`racing_pick_next_item` 0x08B921,
  list from 0x1803); which kinds appear in which race was not followed.
- (Answered: [0x18F1] is the player's speed; the next race follows only 1st place with all coins,
  for four races.)
