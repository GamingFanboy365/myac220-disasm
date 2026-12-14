# Rope Skipping

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 236 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Mini Game → ACTION, entry 15 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 236` |

A timing game: two boys turn a long rope and the player makes the girl between them jump it
*(observed)*.

Program 0x23 is shared with 10 other games: [Spring Mice](235-spring-mice.md), Link Water Pipe, Classic Tangram, Brain Age Test, Block Construction, Fruit Family, [Flag Match](242-flag-match.md), Wonderful Pompon, [Trampoline](253-trampoline.md), [Fishing](254-fishing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 236 at 0x0802EA calls **`ropeskipping_main` (0x085CF2)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 336 at 0x0802F8 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- A parchment scroll at the top shows a money-bag icon, **RECORDS 0000** and **GOAL 0015**.
  Five small girl icons at the bottom right are the tries.
- "READY ?", then "GO!". A large counter above the girl counts successful jumps (0, 1, 2, 3).
- The rope speed changes; the game says so with "SLOWER!" (seen at frames 600–700).
- When the rope catches the girl she falls (frame 800) and a try is lost.
- In the generic run the count reached 3 while A was being pressed, the tries ran out and "GAME
  OVER" appeared at frame 1600; the game then left to the menu (frame 1682, `-c 236`).

*(code, bank 2, seventh pass)* RECORDS on the scroll is [0x1605] and GOAL is [0x1604]
(`ropeskipping_draw_records_goal` 0x07B9EB). A jumps only while the girl is standing (sfx 0x38,
`ropeskipping_jump_key` 0x084C71). She is caught when the rope reaches phase 0x0B while she is on
the ground (sfx 0x4C, `ropeskipping_check_caught` 0x084C9C); a fall costs a try, and with none
left the game ends (`ropeskipping_update_girl` 0x07BBDF). The rope's speed changes at random
(`ropeskipping_update_rope_speed` 0x084B90): every 10 rope turns one of 3 speeds is picked
(rand mod 3), and when it differs from the current one sfx 0x4D plays and a speed message
(sprite 0x19, one frame per speed) slides in from the left across y 0x78
(`ropeskipping_draw_speed_message` 0x07BDA2) *(code, tenth pass; observed "SLOWER!" in frames
560–680)*. At the end a message shows the count, then the game
exits to catalog + 100 (`ropeskipping_end_sequence` 0x07BEFC).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives A to jump and describes watching the changing rope speed and timing the jumps.

## Controls

| Button | Action |
|--------|--------|
| A | jump, only while standing *(observed: the counter rose during A presses; code 0x084C71)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

READY ? → GO! → play → GAME OVER → menu *(observed)*. The goal of 15 jumps was not reached, so
what follows it was not seen.

## Graphics

*(observed)* A forest clearing with giant red-capped mushrooms and clover leaves; three large
character sprites; yellow outlined text.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 76–112 sample starts per 300 frames while the game ran.
Most started waves: 0x149CDB, 0x150DD1, 0x14DC5F.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08). A "FASTER" message is likely but was not seen *(inferred)*.

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `ropeskipping_main` / `ropeskipping_init` | 0x085CF2 / 0x085C7D | per-frame handler (states 0 set-up, 1 play, 2 end) / entry |
| `ropeskipping_round_init` / `ropeskipping_screen_setup` | 0x084B37 / 0x07B97F | state 0 |
| `ropeskipping_draw_records_goal` / `ropeskipping_draw_tries` | 0x07B9EB / 0x07BAD0 | RECORDS and GOAL / tries left |
| `ropeskipping_jump_key` / `ropeskipping_check_caught` | 0x084C71 / 0x084C9C | A jumps / caught at rope phase 0x0B |
| `ropeskipping_update_rope_speed` / `ropeskipping_draw_rope` | 0x084B90 / 0x07BBAC | rope speed and phase / drawing |
| `ropeskipping_update_girl` / `ropeskipping_update_count` | 0x07BBDF / 0x07BDED | jump and fall, tries / jump counter |
| `ropeskipping_end_sequence` | 0x07BEFC | state 2: end message, exit to catalog + 100 |
| [0x1603] / [0x1604] / [0x1605] | RAM | tries / GOAL / RECORDS |
| [0x1609] / [0x160C] | RAM | jump state (0 standing, 1 jumping, 2 caught) / rope phase |
| `ropeskipping_draw_speed_message` | 0x07BDA2 | the speed message (sprite 0x19) |

## Open questions

- What happens on reaching GOAL 15 (next level, faster rope)? How is RECORDS kept?
