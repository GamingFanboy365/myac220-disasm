# Spring Mice

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 235 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Mini Game → ACTION, entry 14 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 235` |

A vertical jumping game: a mouse on a pogo spring bounces up a column of small floating ledges in
a night sky *(observed)*.

Program 0x23 is shared with 10 other games: [Rope Skipping](236-rope-skipping.md), Link Water Pipe, Classic Tangram, Brain Age Test, Block Construction, Fruit Family, [Flag Match](242-flag-match.md), Wonderful Pompon, [Trampoline](253-trampoline.md), [Fishing](254-fishing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 235 at 0x0802D4 calls **`springmice_main` (0x069B6C)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 335 at 0x0802E2 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1" (also on a small badge at the top left). A green leafy HUD strip at the bottom shows
  **TIME 02:00** counting down, **ALTITUDE 000.00 CM** and **GOLD 00000**.
- The mouse starts on a blue ledge and bounces continuously. Short orange ledges float at
  different heights; silver balls lie on some.
- Picking up an item shows "+10" and adds 10 to GOLD (00010 at about frame 800, 00020 by frame
  2000).
- ALTITUDE rose to 021.60 CM at frame 2100 and fell back when the mouse dropped to lower ledges.
- The mouse leaving one side of the screen came back at the other side *(inferred from frames
  800–900)*.
- The clock runs at about real time (01:51 at frame 700, 01:41 at frame 1300, 01:19 at frame
  2600). The time-out was not reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to steer and A to jump, and describes climbing a tower.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | steer the mouse in the air *(observed)* |
| A | jump *(from the Denver overview; the bouncing itself is automatic in the emulator)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → play *(observed)*.

## Graphics

*(observed)* A dark blue starry sky with faint clouds, thin orange and blue ledges, a vine-framed
HUD in yellow and green.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 56–81 sample starts per 300 frames throughout. Most started
waves: 0x148BBF, 0x148AE1, 0x14F495.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2).

## Open questions

- Is there a target altitude per level? Does A give a higher jump?
