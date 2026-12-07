# Fishing

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 254 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Main menu carousel, entry 10 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 354 (program 0x01, the menu, in bank 0) |
| Start the game directly | `myac220emu ROM -c 254` |
| Start at the settings screen | `myac220emu ROM -c 354` |

Lake fishing from a boat: pick a lure, cast, and land a quota of fish before the clock runs out.

Code entry points *(code, bank 2)*: same dispatcher as Trampoline (getter 0x085832, call site
0x080180, table at CPU 0x8194). Slot 254 lands on 0x0803BE, which calls **0x085AA0**
(per-frame routine) and then the frame wait 0x085C3C with argument **2**. The getter is read 125
times in 300 frames, i.e. about every second frame *(observed)*. Settings: slot 354 → 0x0A1916 →
**0x09993A** in bank 0.

## Gameplay

*(observed)*

1. "LEVEL 1" over a lakeside scene with a wooden house and a jetty.
2. **CHOOSE LURE**: a lure picture between yellow arrows (green, yellow and other lures seen).
3. The angler stands in a boat at the bottom of the screen. HUD: a distance bar labelled "YRDS"
   with a number that rises and falls, a vertical gauge at the right, a fish count "00/06" at
   bottom left and a clock starting at **04:00** at bottom right.
4. After the cast the view changes to an underwater scene with weeds and swimming fish; the lure
   and line are drawn, and the YRDS number counts the line in.
5. When the line is in, the game returns to CHOOSE LURE.

No fish was landed in the scripted run (the count stayed 00/06). The clock counted about one
second per 66 emulated frames (04:00 → 03:35 between frames 350 and 2000).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | change lure on CHOOSE LURE *(observed)* |
| A | confirm the lure; cast (the YRDS number oscillates before the cast); reel *(observed that A confirms and casts; reeling inferred)* |
| Up / Down / B | effect not determined *(observed: B does not leave CHOOSE LURE)* |

## Settings screen

Title "FISHING SETTINGS" *(observed)*: **CHOOSE CHARACTER**, two figures (a fair-haired boy and a
girl with a coloured cap, the same two figures as on the Trampoline screen). The girl was the
angler drawn after that character was chosen. A starts the game.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x09A2DD (bank 0);
the game reads RAM 0x0001 at 0x085A7D (bank 2). Same marker scheme as Tennis.

## Screens and modes

Settings → LEVEL 1 → CHOOSE LURE → surface view → underwater view → CHOOSE LURE *(observed)*.
A landed fish, level 2 and time-out were not reached in play.

In code *(bank 2, `fishing_run_state` 0x085B3F)* the state [0x1600] is 0 level set-up, 1 LEVEL
banner, 2 and 6 play (one input routine, sub_084EAF), 3 lose message (sound 15, then the menu), 4
level clear (sound 12, next level), 5 final message (then the menu) and 7 catch message (sound
0x51; the fish and lure variables 0x1AB1–0x1AC2 are reset and play goes on). The level count and
what leads to states 3–5 were not traced. The settings block's word 2 (the character) is copied
to [0x1642] (`fishing_read_settings` 0x085A68).

## Graphics

*(observed)* A painted lakeside background (house, jetty, trees, mountains, sky) for the surface
view; an underwater background with weeds; sprites for the angler and boat, fish, lure and line,
and the HUD. The CHOOSE LURE box is drawn over a darkened surface view.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 254`, A pressed every 40 frames from
frame 200, with short Left, Right and Up holds) recorded 435 distinct sprite images (2-bpp 24, 4-bpp
49, 6-bpp 362; most common sizes 64×32 (85), 64×64 (65), 32×16 (55)), 7 layer images and no
meta-sprites. The run starts the game directly, so it covers only the screens reached with that
input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Continuous background music (many repeating samples
from frame 14, for example waves 0x149EA9, 0x150DD1, 0x14EB99), with effects for the lure choice
(0x09AC04), the cast and the reel.

## Unused content

None found yet. Checked: both characters are selectable; several lures can be cycled.

## Notes for ports

- Logic at 30 Hz (wait argument 2).
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378.

### Code map

*(code; settings in bank 0, game in bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `fishing_settings` | 0x09993A (bank 0) | settings screen (catalog 354) |
| `fishing_settings_write_handoff` | 0x09A2C9 (bank 0) | writes the block at RAM 0 |
| `fishing_main` | 0x085AA0 | per-frame handler |
| `fishing_read_settings` | 0x085A68 | block word 2 → [0x1642] |
| `fishing_run_state` | 0x085B3F | switch on the state |
| `fishing_level_banner` | 0x082755 | state 1 |
| `fishing_msg_catch` | 0x08294C | state 7 |
| `fishing_msg_level_clear` / `fishing_msg_lose_then_exit` | 0x082869 / 0x0827EF | states 4 / 3 |
| [0x1600] | RAM | state 0–7 |
| [0x1601] | RAM | frame counter |
| [0x1602] | RAM | level, 0-based |
| [0x1642] | RAM | character from the settings |
| 0x1AB1–0x1AC2 | RAM | current fish and lure |

## Open questions

- How many lures are there, and do they attract different fish?
- What does the vertical gauge at the right measure (line tension *(inferred)*)?
- What do later levels change (quota, time, fish)?
