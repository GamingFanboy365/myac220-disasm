# Cylinders (CYLINDERS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 429 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → PUZZLE, entry 30 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 429` |

A piece-placing puzzle in a pipe works: numbered cylinder pieces are taken from a side tray and
laid on a grid under numbered outlets on the top pipe *(observed: picking and dropping a piece)*.
The goal is probably to place the pieces so that each outlet's number is matched or the flow is
connected *(inferred; no level was finished)*. Program 0x51 also runs
[Button Jumper](424-button-jumper.md), [Earn Stars](427-earn-stars.md),
[Dudu Rush](426-dudu-rush.md), [Earth Shaker](428-earth-shaker.md),
[Balance Ball](421-balance-ball.md), [Balloon Archer](422-balloon-archer.md),
[Air Defense](420-air-defense.md), [Bubble Shooter](423-bubble-shooter.md) and
[Colorful Box](425-colorful-box.md).

Code entry points *(code, bank 5)*:

- `main` case 429 at 0x08FC37 calls **`cylinders_main` (0x0933F3)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08FC40).
- The twin case 529 at 0x08FC45 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.
- `cylinders_main` itself stops the music, fades out and calls `exit_to_catalog` on its exit path
  (0x09341C–0x093430) *(code)*.

## Gameplay

*(observed)*

- **SELECT LEVEL** box with a number and arrows (Left/Right change it, A starts). Level 2 could be
  chosen at once, so the levels are not locked at first *(observed)*.
- Screen: a large grey concrete grid at the left, a dark tray at the right below a green tank with
  a red valve wheel, everything framed by steel pipes. On the top pipe sit small teal outlets
  with numbers.
- Level 1: one outlet marked **2** and, in the tray, one horizontal cylinder marked **2** with a
  measuring-scale pattern. Level 2: outlets **3** and **2**, and two upright cylinders 2 and 3 in
  the tray.
- An arrow cursor moves freely. A on a tray cylinder picks it up; it follows the cursor; A again
  drops it on the grid (seen at the left edge of the tray area).
- B returns to SELECT LEVEL (screen goes black, then the box).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the arrow (and a held cylinder) *(observed)* |
| A | pick up / drop a cylinder; confirm the level *(observed)* |
| B | back to SELECT LEVEL *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

SELECT LEVEL → play → (B) SELECT LEVEL *(observed)*. A solved level was not reached.

## Graphics

*(observed)* Industrial style: brushed-steel pipes, rivets, a glossy green tank, grungy concrete
grid; metallic cylinder pieces with yellow numbers.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 36–55 sample starts per 300 frames, only 9
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `cylinders_main` | 0x0933F3 | per-frame handler |
| `cylinders_init` | 0x09320D | on entry: video, game RAM 0x1600.. (0x357 words) cleared, [0x1602] = 1, music 1 |
| `cylinders_translate_input` | 0x09329E | first active key → a PC virtual-key code in [0x161C] (0x25 Left, 0x26 Up, 0x27 Right, 0x28 Down, 0x41 A, 0x42 B), its state (1 released, 2 held, 3 pressed) in [0x161D]; skipped while the mode [0x1603] is 1 |
| [0x1600]/[0x1601] | RAM | 32-bit frame counter |
| [0x1603] | RAM | mode |
| [0x161C] / [0x161D] | RAM | key code / key state of the frame |

The translation to Windows virtual-key codes suggests the game logic was first written for a PC
*(inferred)*.

## Open questions

- The rule that ends a level (does water run from the valve through the cylinders?); whether
  cylinders can be turned between horizontal and vertical; how many levels SELECT LEVEL offers.
