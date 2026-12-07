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

## Controls

| Button | Action |
|--------|--------|
| A | accelerate *(observed: the kart moved only after A was held)* |
| Left / Right | steer *(inferred; the kart turned during the presses but the effect was not measured)* |
| B | not determined (item use or brake?) |
| Up | not determined |

## Settings screen

None.

## Screens and modes

Countdown → race *(observed)*. No results screen was reached.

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

## Open questions

- What the coins and items do, and which button uses an item.
- Number of computer karts (the position went down to 5th at least).
