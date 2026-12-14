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
Once the pieces are laid, A on the red valve wheel turns it and water runs; the level is then
judged cleared or failed *(code, see Rules)*. What exactly makes a layout right is not yet known
*(no level was finished in the emulator)*. Program 0x51 also runs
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

### Rules

*(code, bank 5)*

- **25 levels.** On SELECT LEVEL, Left and Right step the level down and up within 1–25, A starts
  it and B leaves the game (mode 2, exit to the catalog) (`cylinders_level_select_input`
  0x0911D9, switch table 0xBC30).
- Play phases [0x1604]: 0 LEVEL banner, 1 placing, 2 water running, 3 cleared, 4 failed.
- A works on release (`cylinders_click` 0x025F51). With nothing held and the arrow on the valve
  (x 0xFB–0x121, y 0x24–0x4A) the valve starts turning ([0x18D3] = 1, sfx 0x32); otherwise A picks
  up the cylinder under the arrow, or drops the held one on the grid or back in the tray.
- The water only flows after that valve click: the wheel turns for 56 frames and at frame 32
  `cylinders_start_flow` (0x022366) runs and the play phase becomes 2 (`cylinders_draw_valve`
  0x044B0B).
- **Streams** *(tenth pass)*. Water flows from each outlet as a path of segments that advances
  one 27-pixel cell at a time in its direction; each new segment's kind comes from the grid cell
  entered (`cylinders_advance_stream` 0x02267E). When the heads of two streams reach the same cell
  they are joined: the later stream gets state 1, or an earlier stream's first segment becomes
  kind 7 with state 2 (`cylinders_merge_streams` 0x02221B; that this is streams meeting is
  *inferred*). Type-6 cylinders spill drops, at most 50 at once, offset by the orientation of the
  cylinder's end (`cylinders_spawn_drop` 0x04690C).
- When the flow has finished, `cylinders_check_result` (0x026253) compares two counts and sets
  phase 3 (cleared) or 4 (failed). What the two counts are was not followed.
- A failed level shows message frame 0 with sfx 0x16 and restarts the same level after 140 frames;
  a cleared level shows message frame 3 with sfx 8 and goes to the next level; after level 25
  frames 1 and 2 are shown and the game returns to SELECT LEVEL (`cylinders_draw_result` 0x0486C4).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the arrow (and a held cylinder) *(observed)* |
| A | pick up / drop a cylinder; confirm the level *(observed)* |
| B | in play: back to SELECT LEVEL *(observed)*; on SELECT LEVEL: leave the game *(code, 0x0911D9)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

SELECT LEVEL → play → (B) SELECT LEVEL *(observed)*. Play → cleared → next level, or failed → the same level; after level 25 back to SELECT LEVEL *(code)*. A solved level was not reached in the emulator.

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
| `cylinders_level_select` | 0x091248 | mode 0: SELECT LEVEL |
| `cylinders_level_select_input` | 0x0911D9 | Left/Right level 1–25, A play, B exit |
| `cylinders_play` | 0x0262FA | mode 1: set-up, input, keys, result, drawing |
| `cylinders_level_setup` | 0x020000 | builds the level from per-level code |
| `cylinders_play_keys` | 0x025FCA | A released → `cylinders_click`; B → SELECT LEVEL |
| `cylinders_click` | 0x025F51 | valve, pick up or drop |
| `cylinders_draw_valve` | 0x044B0B | valve animation; starts the flow |
| `cylinders_check_result` | 0x026253 | clear or fail after the flow |
| `cylinders_draw_result` | 0x0486C4 | messages, restart or next level |
| [0x1602] | RAM | level 1–25 |
| [0x1604] | RAM | play phase |
| [0x161E] | RAM | a cylinder is held |
| [0x1622] / [0x1623] | RAM | arrow x / y |
| [0x18D3] | RAM | valve turning |
| `cylinders_advance_stream` / `cylinders_merge_streams` | 0x02267E / 0x02221B | water path, one cell a step / two streams meeting |
| `cylinders_spawn_drop` | 0x04690C | drops from type-6 cylinders, at most 50 |

The translation to Windows virtual-key codes suggests the game logic was first written for a PC
*(inferred)*.

## Open questions

- What `cylinders_start_flow` computes and which two counts decide clear or fail; whether
  cylinders can be turned between horizontal and vertical. (Answered: the water runs only after
  the valve is clicked, and SELECT LEVEL offers 25 levels.)
