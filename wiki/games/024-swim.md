# Swim

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 24 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Main menu carousel, entry 17 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 124 (program 0x01, the menu, in bank 0) |
| Start the game directly | `myac220emu ROM -c 24` |
| Start at the settings screen | `myac220emu ROM -c 124` |

A freestyle swimming race: the player against three computer swimmers. Swim is the only carousel
game in program 0x42; Run, Fencing and Racing are 0x43 in the same bank, and both programs use the
same dispatcher *(code)*.

Code entry points *(code, bank 4)*:

- Start-up copies the catalog number to RAM 0x214F at 0x090E64; getter 0x09211F.
- The dispatcher at 0x08E1E2 (limit 0x14C, table at CPU 0x8194) sends slot 24 to 0x08E224, which
  calls **0x084EA6** and then the frame wait 0x03FFB8 with argument 1 (logic every frame).
- Settings: slot 124 → 0x0A17B5 → **0x00F30D** in bank 0.

## Gameplay

*(observed)*

- Four swimmers on the blocks, labelled (top to bottom) **COM3**, **COM2**, **COM1** and **1P**.
- **READY!**, then **GO!** (about frame 400 with `-c 24`), the dive, and the race.
- HUD: at the top left a curved gauge next to a small swimmer's head; its arc changes colour
  (green, yellow) during the race. At the top centre, a digital clock **0.000**.
- The camera follows the player's swimmer (red cap). At about frame 1 400 the swimmers reached the
  wall and turned (clock about 36–39 s).
- With `-c 24` the player's swimmer dives and swims with **no input at all**, and the race looked
  the same with no input, with A pressed every 8 frames, with A and B alternating, and with Left
  and Right alternating: in all four runs the clock and the swimmers' places matched at frame
  1 500 (clock 40.0 s).
- The finish and any results screen were not reached (2 400 frames).

**Clock speed**: the clock showed about 40 s at frame 1 500, 1 100 frames (18.3 s at 60 frames per
second) after GO, i.e. it runs about 2.1 times faster than real time. In the settings-start run it
went from 0.064 (frame 600) to 40.672 (frame 1899), about 1.9 times real time. Run's clock, in the
same bank, runs at real time *(observed)*. This is the game's own rate, not emulator timing: the
clock adds 32, 34 or 37 thousandths every frame (1.9–2.2 × real time at 60 frames a second), the
step chosen by the event; a direct start, with no settings marker, uses the fastest step
(`swim_update_clock` 0x085421, `swim_clock_rate` 0x084EEE) *(code, bank 4)*.

## Controls

| Button | Action |
|--------|--------|
| A (repeated presses) | swim *(observed after a start from the settings screen, one comparison; see below)* |
| B, Left / Right | not tested after a settings start; no effect after a direct start |

Two races were started from slot 124 with the default event (A at frame 200, GO at about frame
596). With A pressed every 8 frames from frame 560, the player's swimmer reached the turn wall at
frame 1899 (clock 40.672). With no input after the settings screen, at the same clock the swimmer
was still in mid-pool, switching between swimming and an upright, resting pose *(observed)*.

After a **direct** `-c 24` start, no tested input (none, A, A/B alternating, Left/Right
alternating) changed anything: the clock and the swimmers' places matched at frame 1 500. The
player's swimmer seems to be computer-controlled when the settings hand-over is missing
*(inferred)*.

*(code)* The swimmer is not computer-controlled: its speed never falls below 16, so it swims
without input. A presses less than 16 frames apart (8 frames apart in a second stroke mode) raise
the speed up to 31, and 40 frames without a press drop it back to 16; B, once, in the last phase
uses the gauge (`swim_player_input` 0x085261). Presses every 8 frames are not fast enough in the
8-frame mode, which may be why the direct-start runs showed no change *(inferred; which mode a
direct start uses was not traced)*.

## Settings screen

Title "SWIM SETTINGS" *(observed)*: **SELECT EVENT** with **100m FREESTYLE**, **200m FREESTYLE** and
**400m FREESTYLE**, chosen with Up/Down. Footer: SELECT, A OK, B BACK.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x00F7C9 (bank 0);
the game reads RAM 0x0001 at 0x084F03 (bank 4).

## Screens and modes

Settings → blocks with lane labels → READY! → GO! → race → turn *(observed)*.

## Graphics

*(observed)* An indoor pool in perspective with blue water, yellow lane ropes with white floats,
starting blocks, tiled sides and a grandstand with spectators and sponsor-style boards behind. A
"2008" board is visible on the far wall. The camera cuts between a view from the blocks and a
side-on follow view.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 24`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 966 distinct sprite images (2-bpp 327, 4-bpp 98,
6-bpp 541; most common sizes 64×32 (153), 64×16 (108), 64×8 (103)), 196 layer images and 39
meta-sprites. The run starts the game directly, so it covers only the screens reached with that
input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Few sample starts (3–15 per 300 frames: waves
0x131E84, 0x12B62C, 0x1276CE, 0x135BDC), but the recorded level stays steady from about 6 s on,
so long looping samples (crowd or water) are likely *(inferred)*.

## Unused content

None found yet. Checked: the three events are selectable.

## Notes for ports

- Logic every frame (wait argument 1).
- The race clock advances about 1.9–2.2 displayed seconds per real second by design *(code)*; a port
  should keep the per-frame step.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `swim_main` / `swim_init` | 0x084EA6 / 0x084F3E | per-frame handler / set-up on entry |
| `swim_clock_rate` | 0x084EEE | clock step 2/4/8 by event if the 999/888 marker is set, else 8 |
| `swim_setup` | 0x084F8A | state 0: screen, swimmers, race variables |
| `swim_race` / `swim_update_phase` | 0x0851FB / 0x085487 | state 1: phases intro → ready → start → swim → finish |
| `swim_player_input` | 0x085261 | press rate sets the speed 16–31; B uses the gauge once |
| `swim_update_clock` / `swim_draw_clock` | 0x085421 / 0x06D875 | 32/34/37 thousandths a frame; max 9:59.999 |
| `swim_result` / `swim_result_input` | 0x085697 / 0x085709 | state 2: result board; A again, B leave |
| [0x1601] / [0x1609] | RAM | state 0–2 / race phase 0–4 |
| [0x1602]:[0x1603]:[0x1604] | RAM | clock min : s : thousandths |
| [0x1608] | RAM | clock step selector |
| [0x1611] | RAM | player's speed 16–31 |
| 0x1746 / 0x1769 / 0x178C / 0x17AF | RAM | swimmer records (player first) |

## Open questions

- Which stroke mode a direct start uses, and so why A every 8 frames changed nothing there. (The
  press rate sets the speed and the fast clock is the game's own rate *(code)*.)
