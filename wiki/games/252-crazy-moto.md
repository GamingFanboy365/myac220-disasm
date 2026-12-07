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

Countdown → race *(observed)*. No title, results or retry screen was reached.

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

**The sound stops for good** at about frame 2309 (about 34 s after GO) and does not start again,
even in a 6 000-frame run, while the race carries on. City Battle (frame 2348) and Racing (about
frame 1950) do the same; Mini Fighter does not. Either the tune does not loop and no other sound
is played, or the emulator misses something; it was not traced.

Repro: `MYAC_SPU_TRACE=1 myac220emu ROM -c 252 -f 6000 -i C:200:200:204`. The count of
`spu start` lines per 300 frames drops to 0 from frame 2400 on.

## Unused content

None found yet. Checked: only the dispatcher; the routine for values 0 and 100 (0x034205) was not
run.

## Notes for ports

- Logic every frame (wait argument 1).
- Bank 6 keeps the catalog number in RAM 0x214F.
- The race clock runs at real time at 60 frames per second in the emulator.

## Open questions

- Number of laps and what ends the race.
- Is there a brake, boost or jump?
- Why does all sound stop after about 2 300 frames?
