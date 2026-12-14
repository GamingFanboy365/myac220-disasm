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

### Rules

*(code, bank 5)*

- **Layout.** Each stage is a 7 × 9 grid read from the table at 0x9F1C (0x7E words a stage) into
  0x160C. Pad types 1–3 are counted as the pads to clear ([0x160A]); 4–8 are special pads; 9 is the
  start pad, where the girl is placed ([0x1749]/[0x174A]); 10 is the goal pad ([0x174B]/[0x174C])
  (`buttonjumper_load_stage` 0x07E245, compares at 0x07E3E7, 0x07E408, 0x07E42E). The dark **A**
  pad and the white **Z** pad seen on stage 1 are presumably the start and goal *(inferred)*.
- **Items.** From stage 11 on some pads carry an item. It bobs with the girl's hops; when she lands
  on its pad it is thrown in the direction she hopped, otherwise its timer runs out and the cell
  under it is rewritten (`buttonjumper_draw_item_hopping` 0x0560D7,
  `buttonjumper_draw_item_thrown` 0x056356).
- **Stage change.** Between stages the old and new pond layouts slide past each other for 0x7E
  frames before play resumes; a cleared stage steps the stage [0x1604] and loads the next layout
  (`buttonjumper_draw_stage_change` 0x055337).
- **20 stages.** After the 20th the screen phase becomes 2: an all-clear message (sprite 0x22
  frame 3) with the total TIME as minutes:seconds ([0x1602]/[0x1603]) below it (0x055337,
  `buttonjumper_draw_all_clear` 0x0570FA, `buttonjumper_draw_clear_time` 0x056DBC).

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
clearly. In code: stage change (phase 0) → play (phase 1) → after stage 20, all clear with the
total time (phase 2) *(code, see Rules)*.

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
| `buttonjumper_load_stage` | 0x07E245 | 7 × 9 layout from 0x9F1C; counts pads, start and goal |
| `buttonjumper_draw_stage_change` | 0x055337 | layouts slide past; next stage; all clear after 20 |
| `buttonjumper_draw_all_clear` / `buttonjumper_draw_clear_time` | 0x0570FA / 0x056DBC | phase 2 message and time |
| `buttonjumper_draw_item_hopping` / `buttonjumper_draw_item_thrown` | 0x0560D7 / 0x056356 | items from stage 11 |
| 0x160C | RAM | stage grid, 7 × 9 |
| [0x160A] | RAM | pads to clear (types 1–3) |
| [0x1602]/[0x1603] | RAM | total time kept for the all-clear screen (minutes:seconds) |
| [0x1604] | RAM | stage, 0-based (20 stages) |
| [0x1749]/[0x174A] / [0x174B]/[0x174C] | RAM | start / goal cell |
| [0x173C] | RAM | key bits of the frame (masked to the low byte by the handler) |

## Open questions

- Why Down did not work at the corner (a hop not finished, or a rule about direction?); whether
  every pad must be used.
