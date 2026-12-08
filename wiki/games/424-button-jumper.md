# Button Jumper (BUTTON JUMPER)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 424 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → PUZZLE, entry 28 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 424` |

A stepping-stone puzzle on a pond: a girl hops from one blue button pad to the next, and each pad
she leaves sinks, from the pad marked **A** towards the pad marked **Z** *(observed: pads sink
behind her)*. The aim is probably to reach Z having stepped on every pad *(inferred)*. Program
0x51 also runs [Earn Stars](427-earn-stars.md), [Cylinders](429-cylinders.md),
[Dudu Rush](426-dudu-rush.md), [Earth Shaker](428-earth-shaker.md),
[Balance Ball](421-balance-ball.md), [Balloon Archer](422-balloon-archer.md),
[Air Defense](420-air-defense.md), [Bubble Shooter](423-bubble-shooter.md) and
[Colorful Box](425-colorful-box.md).

Code entry points *(code, bank 5)*:

- `main` case 424 at 0x08FBC9 calls **`buttonjumper_main` (0x07F174)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08FBD2).
- The twin case 524 at 0x08FBD7 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- HUD: **STAGE 01** at top left, **TIME 00:00** at top right counting up at about real time.
- At the start the pads fly in and settle as a path over the pond: on stage 1 a row of four pads
  along the top, from the dark **A** pad at the right, then a column of four pads down to a white
  **Z** pad.
- The girl (purple hair, propeller cap) starts on the A pad. Each accepted Left press made her hop
  to the next pad, and the pad behind her sank (the A pad dropped away first).
- Down presses at the corner did not move her in two runs, and some Left presses during a hop
  were ignored. B (or a failure) made the pads fly in again and the stage restart with TIME
  00:00.

## Controls

| Button | Action |
|--------|--------|
| Left / Right / Up | hop to the neighbouring pad *(observed for Left)* |
| Down | no hop seen at the corner *(observed; not understood)* |
| B | restart the stage *(observed in the generic run; not isolated from a failure)* |
| A | no visible effect *(observed)*; not read: the input routine reads the D-pad and B only *(code, `buttonjumper_read_input` 0x07F06C)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

STAGE nn → play *(observed)*. Reaching Z, a fall into the water, and stage 2 were not seen
clearly.

## Graphics

*(observed)* A bright pond with lily pads, reeds and far hills; glossy blue button pads; a chibi
girl sprite; orange-framed HUD boxes with yellow digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 36–54 sample starts per 300 frames, 12
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*. Hops take some frames; presses during a hop were dropped *(observed)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `buttonjumper_main` | 0x07F174 | per-frame handler |
| `buttonjumper_init` | 0x07E6D5 | on entry: video, RAM clear, start values 0x174D/0x174E, music 1 |
| `buttonjumper_read_input` | 0x07F06C | D-pad and B into the key bits [0x173C] |
| `buttonjumper_draw` | 0x057155 | six drawing routines; sprite count in [0x1606] |
| [0x173C] | RAM | key bits of the frame (masked to the low byte by the handler) |

## Open questions

- Why Down did not work at the corner (a hop not finished, or a rule about direction?); whether
  every pad must be used.
