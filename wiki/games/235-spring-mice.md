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
- The clock starts at 120 s per level and counts one second per 30 logic ticks; at 0 the time-up
  message is shown (sound 0x31) and the game ends *(code, `springmice_tick_timer` 0x069972,
  `springmice_phase_messages` 0x069A2C)*. A level clear advances the level number [0x160E] and fades
  out to the next level; a final message ends the game after the last level *(code)*.

### Rules *(code, bank 2, tenth pass)*

- **Level end**: a kind-3 ledge item is the goal. Landing on it gives gold, sfx 0xC and mouse
  state 2, and stops the scroll; `springmice_read_input` then plays a short animation (at
  0x069881) and sets the level-clear phase [0x1612] = 101 (`springmice_update_ledge_item`
  0x06905C).
- **Items**: kind 1 adds its table value to GOLD (sfx 0x32); kind 2 adds 20 s to the clock
  [0x160C] (sfx 0x32).
- **Ledges** (`springmice_update_ledges` 0x06930A): ledges move and bounce between per-ledge
  limits; kind 0x2E ledges crumble once landed on and then vanish; kind 0x34 ledges are
  checkpoints. Falling below y 0x258 restarts from the last checkpoint, not from the start
  (`springmice_restart_from_checkpoint` 0x07FDA7).
- **6 levels**, with 14, 16, 15, 16, 16 and 19 ledges (`springmice_load_ledges` 0x07FC15).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to steer and A to jump, and describes climbing a tower.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | steer the mouse in the air *(observed)* |
| A | the Denver overview gives "jump", but the input routine `springmice_read_input` (0x069731) reads only Left and Right (key codes 2/3: sprite and x speed −6/+6); the bounce is automatic *(code)* |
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

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `springmice_main` | 0x069B6C | per-frame handler |
| `springmice_level_setup` | 0x07FF36 | per level: clock 120 s, LEVEL banner, ledge table from flash 0xCD8F |
| `springmice_read_input` | 0x069731 | Left/Right steering |
| `springmice_scroll_objects` | 0x0698F3 | scrolls the 20 ledge entries |
| `springmice_tick_timer` | 0x069972 | one-second clock, time-up |
| `springmice_phase_messages` | 0x069A2C | banners, level clear, end |
| [0x160B] | RAM | exit flag |
| [0x160C] / [0x160D] | RAM | clock (s) / tick counter |
| [0x160E] / [0x160F] | RAM | level / level-set-up flag |
| [0x1612] | RAM | phase: 0 play, 100 banner, 101 level clear, 102 final, 103 time up, 104 other end |
| [0x1617] | RAM | gold (digits 0x1618–0x161C) |
| [0x161E]/[0x161F] | RAM | altitude |
| [0x17B3], [0x17B7], [0x17BB] | RAM | mouse state, x, x speed |
| `springmice_update_ledge_item` | 0x06905C | items: gold, +20 s, kind 3 the goal |
| `springmice_update_ledges` / `springmice_restart_from_checkpoint` | 0x06930A / 0x07FDA7 | moving, crumbling and checkpoint ledges / restart after a fall |
| `springmice_load_ledges` | 0x07FC15 | ledges of the six levels |

## Open questions

- (Answered: a level ends on landing on the kind-3 goal item, not at an altitude *(code)*. A is
  not read by the input routine *(code)*.)
