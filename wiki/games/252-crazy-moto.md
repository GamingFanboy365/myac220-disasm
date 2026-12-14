# Crazy Moto

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 252 |
| Program ID | 0x61 |
| Flash bank | 6 |
| Menu path | Main menu carousel, entry 14 of 19. No settings screen is shown |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 252` |

A pseudo-3D motorbike race seen from behind the rider, against five computer riders. The code is
the bank-4 [Racing](025-racing.md) engine reused for motorbikes: most `crazymoto_*` race routines
have the same structure as a `racing_*` routine, with their own RAM *(code, bank 6; the pairs are
listed in `symbols/bank6.sym`)*.

Code entry points *(code, bank 6)*:

- Start-up copies the hand-off catalog number to RAM 0x214F at 0x03A2E0; the getter is 0x03ABEA.
- The dispatcher at 0x034851 is a chain of compares, not a jump table. The value 0xFC (252) is
  matched at 0x034881 and goes to **0x03495F**, which calls 0x03B116 and 0x03864F, sets RAM
  0x1FED and 0x1FEE to 1, and calls the frame wait 0x03ADB4 with argument 1 (logic every frame;
  the getter is read every frame *(observed)*).
- The same chain also handles 0x1ED, 0x1E3, 0x160, 0x1CD, 0x1CC, 0x1E1, 0x1E2, 0x1E8 and more,
  for the other programs in bank 6. Values 0 and 100 both go to 0x034951 (calls 0x034205); what
  that routine shows was not examined.

## Gameplay

*(observed)*

- Six riders on the start line. A countdown **3, 2, 1**, then **GO!** (about frame 270 after
  `-c 252`).
- HUD: the position (**1ST** … **6TH**) at the top left with a small progress line and dot under
  it, a race clock **00'00"00** at the top right, and a round pink speedometer with a digital
  **km/h** readout at the bottom right.
- The road has yellow-edged curves, warning signs (bend arrows, an animal crossing sign), palm
  trees, a beach town and a skyline.
- Holding A from frame 250 gave 360 km/h and first place by frame 900.
- Without A the bike stays at 000 km/h and the other riders leave. In a 6 000-frame run with A only
  tapped, the rider stayed in 6th place at 0 km/h and the clock kept running (01'35"44 at frame
  5999); no time limit or end of race was seen.
- The clock counts 10 s per 600 frames, i.e. real time at 60 frames per second.
- With A held from frame 250 for 12 000 frames (and no steering), the race ended at frame 6 197
  with **GOAL!** at a clock of 01'38"75; the rider, slowed by crashes, came 6th. The **RESULTS**
  table (rank, name Com 1–Com 5 / Player, time) followed, with "A OK"; the held A did not
  dismiss it *(observed)*. There are no laps (Rules below).
- B pressed while riding swings the rider round in a punch or kick towards a neighbouring rider
  ([0x189D], the player's attack word, went to 1 at each press) *(observed)*.

### Rules

*(code, bank 6)*

- **No laps.** Each race is a fixed distance [0x185B] set by `crazymoto_course_setup` (0x0266B7)
  from the race number [0x19EA]: 0x5780, 0x4330, 0x5140 and 0x4650 for races 0–3. The player's
  distance (+0x2F of the bike record) grows by the speed each frame; at [0x185B]
  `crazymoto_player_advance` (0x00A87F) records the finish time, shows message 2 (GOAL!) and stops
  the engine sound. The progress dot under the place moves one step every [0x185B]/74.
- **Finish.** After 0x78 frames of autodrive, message 3 with sfx 0xE3 for 1st place, else message
  4 with sfx 0xE4 (`crazymoto_check_finish` 0x00DC5E). The observed 6th-place run wrote message 4
  at frame 6 494 *(observed with `MYAC_WATCH=1862`)*.
- **Attack.** B (key 7) starts one of three attacks (rand % 3, a punch or kick by the sprite) on the
  side of the closest other rider (`crazymoto_player_input` 0x0096EF,
  `crazymoto_attack_target_side` 0x009BC2); the hit test uses the attack's reach offsets
  (`crazymoto_player_hit_riders` 0x009D70). A (key 6) accelerates; Left/Right (keys 2/3) lean the
  bike. No brake was found.
- **Power-up attack.** A fourth attack kind (3) replaces kind 2 when the bike's power-up word
  (+0x2B) is 2; riders hit by it play a separate hit animation (`crazymoto_player_input` 0x0096EF,
  `crazymoto_player_anim_select` 0x00DDB5).
- **Rider animation states** (the player's at [0x1894], bike record +0x1E; computer riders the same
  word in their records): 0 stopped, 1 pulling away, 2 slowing to a stop, 3 riding, 4/5 leaning
  left/right, 6–0xD the four attack kinds to either side, 0xE/0xF hit, 0x10/0x11 hit by the
  power-up attack, 0x12 finished first, 0x13 finished in another place
  (`crazymoto_player_anim_select` 0x00DDB5, `crazymoto_cpu_anim_select` 0x00CC8D). *(Observed with
  `MYAC_WATCH=1894`, A held from frame 250: 3 at frame 272, 1 at 273, 3 riding from 285; 4 while
  Left was held from 500, 5 while Right was held from 600, 6 on a B press at 700, back to 3 each
  time.)*
- **Computer riders.** Each uses one of ten driving kinds (`crazymoto_cpu_drive` 0x00BC4F and
  `crazymoto_cpu_drive_kind0`–`kind9`, 0x00BCA9–0x00C1B0). Kinds 0–3 change their target speed
  once more than 0xA0 ahead of the player and change back once more than 0xA0 behind; kind 7
  follows the player's speed. Riders off screen ahead of a crashed player drop to a quarter of
  their target speed (`crazymoto_cpu_wait_for_player` 0x00C7E6). They attack only after a wait,
  when close to the camera (scale step 2 or less), and between course distance 0x1F4 and
  [0x185D] (`crazymoto_cpu_try_attack` 0x00C313).
- **Contact.** Bikes that touch push each other apart and trade speed, sfx 0xDE
  (`crazymoto_bikes_bump` 0x00A345); off the road the bike slows, sfx 0xDF
  (`crazymoto_player_offroad_slow` 0x00A517); hitting a roadside object near the road edge crashes
  the bike to speed 0, sfx 0xDE (`crazymoto_player_check_crash` 0x00A698). Speed is capped at
  0x17C (`crazymoto_bike_limit_speed` 0x00A764).
- **Road items.** A bike touching an item on the road (sfx 0xD9 for the player) gets power-up 1
  for 600 frames (item kind 0) or 2 for 480 frames (kind 1) (`crazymoto_bike_pickup_item`
  0x038AE7). What the two power-ups do was not followed.
- **Bends** *(tenth pass)*. The bend strength [0x186B] is |bend| >> 4. The curve's sideways
  drift on the player only acts at strength 2 and up and speed above 0x3F
  (`crazymoto_player_curve_drift` 0x00A5A0). Computer riders lean into bends by 0, 8, 0x10 or
  0x18 for strengths ≤ 1, 2–3, 4–7 and 8 and up (`crazymoto_bend_lean` 0x033C52).
- **Road drawing** *(tenth pass)*. The road surface is TEXT layer 0 (four rows of 32-pixel tiles)
  with per-line horizontal offsets; as a bend shifts the lines, new tile columns are copied in
  from the road map on the side the road moves toward (`crazymoto_view_scroll_columns` 0x0311CB,
  `crazymoto_view_init` 0x030CE3) *(code; observed: with it disabled, stale columns stay at the
  left in a bend, frame 1 100)*. The road's motion swaps between 8 road maps and shifts the first
  64 tile numbers of layer 0 by 0x80 a step (`crazymoto_road_frame_step` 0x034185).
- **Bikes.** Six records of 0x30 words at 0x1876 (bike 0 the player). The clock counts to at
  most 99'59"99 (`crazymoto_update_clock` 0x026BC4).

## Controls

| Button | Action |
|--------|--------|
| A | accelerate *(observed: held A → 360 km/h and 1st place)* |
| Left / Right | lean the bike left / right *(code, keys 2/3; observed: the animation state [0x1894] is 4 while Left is held and 5 while Right is held)*; how much this moves the bike across the road was not measured |
| B | punch or kick at the nearest rider *(code, observed while riding)*; at a standstill, held from frame 250 to 900, no effect was seen *(observed)* |
| Up | no effect when held alone *(observed)* |

## Settings screen

None.

## Screens and modes

Countdown → race → GOAL! → RESULTS table *(observed)*. No title screen; the next race and the final
message were not reached.

The code has them *(bank 6)*. The outer state [0x1A33] is 0 load, 5 race, 0xA results, each with
a sub-state [0x1A34]. Race sub-states: 5 set-up, 10 intro (one of four palette sets picked at
random), 15 countdown (3-2-1 once a second, then GO!), 20 race frames, 25 finished (after the
message, 0x28 frames, then the results) (`crazymoto_state_race` 0x039D72). The results screen
orders the six racers and blinks rows; A (key code 6) newly pressed then either starts the next
race (race number [0x19EA] + 1) when [0x1756] is 0, or shows a final message — message 6 when
race [0x19EA] is 3 and the place [0x1749] is 1 or better, otherwise message 5 — and returns to the
menu (`crazymoto_results_input` 0x00FE75, `crazymoto_results_exit` 0x00FF4A). So a game is a
series of races; finishing first in race 3 (the fourth, counting from 0) gives the special
message *(code; reading message 6 as a championship win is inferred)*.

## Graphics

*(observed)* Sky with clouds, a horizon strip with a city, beach umbrellas and palm trees, green
grass and a grey road drawn in perspective with dashed lane lines and yellow edges. The rider and
the opponents are large sprites (cartoon riders with big heads). Roadside signs scale as they
approach.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 252`, A pressed every 40 frames from
frame 200, with short Left, Right and Up holds) recorded 215 distinct sprite images (2-bpp 2, 4-bpp
85, 6-bpp 128; most common sizes 16×16 (28), 32×64 (26), 16×32 (21)), 8 layer images and no
meta-sprites. The run starts the game directly, so it covers only the screens reached with that
input.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Music and effects: 160–200 sample starts per 300
frames, most often waves 0x10A6C5, 0x10A0FB, 0x10A37D, 0x109D95 and 0x0F994D.

The music loops: 162–200 sample starts in every 300-frame window to frame 6000 *(observed)*. An
earlier emulator build lost all sound for good at about frame 2309, when the song looped (also in
City Battle and Racing); the cause was the emulator's beat IRQ, now fixed
([docs/spu.md](../../docs/spu.md) §7, traced with this game).

Repro: `MYAC_SPU_TRACE=1 myac220emu ROM -c 252 -f 6000 -i C:200:200:204` and count the
`spu start` lines per 300 frames.

## Unused content

None found yet. Checked: only the dispatcher; the routine for values 0 and 100 (0x034205) was not
run.

## Notes for ports

- Logic every frame (wait argument 1).
- Bank 6 keeps the catalog number in RAM 0x214F.
- The race clock runs at real time at 60 frames per second in the emulator.
- The game queues sounds in six words 0x184A–0x184F, played and cleared every frame
  (`crazymoto_play_queued_sfx` 0x033CC6, `crazymoto_sfx_queue_clear` 0x025F6F).

### Code map

*(code, bank 6)*

| Routine or RAM | Address | Role |
|---|---|---|
| `crazymoto_main` | 0x03B116 | per-frame handler |
| `crazymoto_state_load` | 0x025FAB | outer state 0: race tables |
| `crazymoto_state_race` | 0x039D72 | outer state 5: sub-states 5–25 |
| `crazymoto_countdown` | 0x039E63 | 3-2-1 and GO! |
| `crazymoto_race_frame` | 0x039FDD | bike, road, opponents, HUD |
| `crazymoto_message_update` | 0x039EDC | messages 1–6 |
| `crazymoto_player_input` | 0x0096EF | A accelerates, B attacks, Left/Right lean |
| `crazymoto_player_advance` | 0x00A87F | distance, progress dot, finish |
| `crazymoto_course_setup` | 0x0266B7 | race distance and layers by race number |
| `crazymoto_check_finish` | 0x00DC5E | message 3 (1st) or 4 |
| `crazymoto_bikes_bump` / `crazymoto_player_check_crash` | 0x00A345 / 0x00A698 | contact and crashes |
| `crazymoto_bike_pickup_item` | 0x038AE7 | road power-ups |
| `crazymoto_player_anim_select` / `crazymoto_cpu_anim_select` | 0x00DDB5 / 0x00CC8D | animation state (+0x1E) |
| `crazymoto_cpu_drive` | 0x00BC4F | ten driving kinds (0x00BCA9–0x00C1B0) |
| `crazymoto_cpu_try_attack` | 0x00C313 | computer attacks near the camera |
| `crazymoto_cpu_wait_for_player` | 0x00C7E6 | quarter speed while the player is crashed |
| [0x1894] | RAM | player's animation state (bike 0 +0x1E) |
| 0x1876 | RAM | six bike records (0x30 words; bike 0 = player) |
| [0x185B] | RAM | race distance |
| `crazymoto_state_results` / `crazymoto_results_input` | 0x00F86A / 0x00FE75 | outer state 0xA |
| [0x1A33] / [0x1A34] | RAM | outer state / sub-state |
| [0x1641] | RAM | frame/timer word |
| [0x1749] | RAM | player's place |
| [0x1756] | RAM | 0 = another race follows |
| [0x1862] | RAM | message number 1–6 (timer [0x1860], length [0x1861]) |
| [0x19EA] | RAM | race number, from 0 |
| 0x184A–0x184F | RAM | sound queue |
| `crazymoto_player_curve_drift` / `crazymoto_bend_lean` | 0x00A5A0 / 0x033C52 | bend drift on the player / computer riders' lean by bend strength [0x186B] |
| `crazymoto_view_init` / `crazymoto_view_scroll_columns` / `crazymoto_road_frame_step` | 0x030CE3 / 0x0311CB / 0x034185 | road layer set-up / new columns in bends / road animation |

## Open questions

- What sets [0x1756] (the end of the series), and what the two road power-ups do.
- (Answered: there are no laps, a race ends at a fixed distance; B attacks, there is no brake.)
