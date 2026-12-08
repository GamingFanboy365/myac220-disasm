# Ice Hockey

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 29 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | Main menu carousel, entry 11 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 129 (program 0x01, the menu, in bank 0) |
| Start the game directly | `myac220emu ROM -c 29` |
| Start at the settings screen | `myac220emu ROM -c 129` |

A shooting challenge on a rink: one skater at the bottom, a goal with a goalkeeper and defenders
at the top, a points target and a countdown. Program 0x32 also holds Curling, City Battle and
several Mini Game entries ([docs/game-list.md](../../docs/game-list.md)).

Code entry points *(code, bank 3)*:

- Start-up copies the hand-off catalog word 0x0412 to RAM **0x2155** at 0x0B5A30 (bank 3 uses
  0x2155, not 0x214F as banks 0, 2 and 4 do).
- The main loop calls the getter 0x0B7135 at 0x0B3AD4, checks the value against 0x18A and jumps
  through the table at CPU 0x800B (bank 3). Slot 29 lands on 0x0B3AF1, which calls **0x065060**
  (per-frame routine) and then the frame wait 0x0AFF98 with argument 1. The getter is read 284
  times in 300 frames, i.e. every frame *(observed)*.
- Settings: slot 129 → 0x0A182E → **0x097A3E** in bank 0.

## Gameplay

*(observed)*

- "LEVEL 01", then "START!". HUD: **SCORE** (0), a clock starting at **00:40**, and **GOAL 400**.
- Pucks slide in from the sides of the rink towards the skater at the bottom. The goalkeeper and
  two or three defenders move in front of the goal.
- The skater moves left and right along the bottom edge.
- No goal was scored in the scripted runs, so the points per goal and the end of the level were
  not seen.
- The clock ran slower than one displayed second per 60 emulated frames: 40 → 22 took about
  2 300 frames in one run (about 128 frames per second). See Open questions.

The SCORE / clock / GOAL layout is the same as Basketball's (bank 0) *(observed)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the skater *(observed)* |
| A | shoot *(inferred; A was pressed often, but no shot was clearly seen)* |
| B, Up | effect not determined |

## Settings screen

Title "ICE HOCKEY SETTINGS" *(observed)*: **CHOOSE CHARACTER**, four heads (red cap, blue cap,
orange, green cap; the same four heads as on the Bowling and Curling screens). The selected head
is drawn larger. A starts the game.

The choice changes the colours in play: after choosing the green head the skater wore a green
helmet and the defenders red shirts; with `-c 29` (no settings) the skater wore a red helmet and
the defenders teal shirts *(observed)*.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x09847F (bank 0);
the game reads RAM 0x0001 at 0x0601C9 (bank 3). Same marker scheme as Tennis.

## Screens and modes

Settings → LEVEL 01 / START! → play *(observed)*. Time-up and level-clear screens were not reached.

## Graphics

*(observed)* A rink seen from behind the skater, with blue side boards forming a V towards the
goal, a red-framed goal, a colourful band of lights and balloons along the top, and sprites for
the skaters, goalkeeper, pucks and HUD.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 29`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 256 distinct sprite images (2-bpp 2, 4-bpp 80,
6-bpp 174; most common sizes 64×64 (33), 32×32 (26), 32×16 (26)), 0 layer images and 14
meta-sprites. The run starts the game directly, so it covers only the screens reached with that
input. No layer image was recorded at all; the playfield may be built from sprites *(inferred, not
checked)*.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* A sample at the start (wave 0x16B443, about
113 frames), two short samples once (0x18015B, 0x180571), and otherwise almost nothing: in a
43 s run only four distinct samples started, and the recorded level stayed low and flat. With the
current build (`-c 29 -f 2700`, with or without A every 40 frames): 2–4 starts per 300 frames,
only 0x16B443 once and 0x122951.

No music by design *(inferred)*: the game never calls `spu_music_start` (a break there is never
hit in 2 000 frames) and leaves the beat counter off *(observed)*. Its only steady sound is wave
0x122951, an 8-bit PCM clip of about 2.9 s restarted by software each time it ends (about every
177 frames) and very quiet (byte values 112–138 only), which looks like crowd ambience
*(inferred)*. Details in [docs/spu.md](../../docs/spu.md) §7.

## Unused content

None found yet. Checked: all four characters are selectable and change the colours in play.

Nothing confirmed. The dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) lists one unreached 473-word routine in bank 3 (0x060F43) that draws sprites through the record at [0x2184] *(code)*. None of it was run, so whether it draws anything is not known; see [Games: unused content](../unused-content-games.md).

## Notes for ports

- Logic every frame (wait argument 1).
- Bank 3 keeps the catalog number in RAM 0x2155.
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378.

### Code map

*(code, bank 3)* `icehockey_main` (0x065060) is the per-frame handler; `icehockey_init`
(0x0608E3) runs on entry; `icehockey_handle_fade_request` (0x0612EE) runs fade requests from the
game record at [0x2184]. The clock and shot routines have not been named.

## Open questions

- How is a shot taken and aimed, and how many points is a goal?
- **Clock speed**: about 128 emulated frames per displayed second here, about 120 in Basketball.
  A game bug, a deliberate slow clock, or emulator timing (timers are not emulated yet)?
