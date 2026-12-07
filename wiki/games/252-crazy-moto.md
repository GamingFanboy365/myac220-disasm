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

A pseudo-3D motorbike race seen from behind the rider, against five computer riders.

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
- The end of the race (laps, finish line, results) was not reached.

## Controls

| Button | Action |
|--------|--------|
| A | accelerate *(observed: held A → 360 km/h and 1st place)* |
| Left / Right | steer *(inferred: the bike leaned during Left and Right presses; not measured)* |
| B | no effect when held alone from frame 250 to 900 *(observed)*; may be a brake while moving (not tested) |
| Up | no effect when held alone *(observed)* |

## Settings screen

None.

## Screens and modes

Countdown → race *(observed)*. No title, results or retry screen was reached in play.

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
| `crazymoto_state_results` / `crazymoto_results_input` | 0x00F86A / 0x00FE75 | outer state 0xA |
| [0x1A33] / [0x1A34] | RAM | outer state / sub-state |
| [0x1641] | RAM | frame/timer word |
| [0x1749] | RAM | player's place |
| [0x1756] | RAM | 0 = another race follows |
| [0x1862] | RAM | message number 1–6 (timer [0x1860], length [0x1861]) |
| [0x19EA] | RAM | race number, from 0 |
| 0x184A–0x184F | RAM | sound queue |

## Open questions

- Number of laps and what ends a race; what sets [0x1756] (the end of the series).
- Is there a brake, boost or jump?
