# Jack Adventure

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 97 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → ACTION, entry 11 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 97` |

A side-view platform game on the polar sea: a boy in a red hood starts on an ice cliff and has
to cross water where a whale swims and ice floes drift *(observed)*.

Program 0x13 is shared with 13 other games: [Crossing](084-crossing.md), [Table Football](085-table-football.md), [Archery](086-archery.md), Color Bead Loops, [Soda Pop](088-soda-pop.md), Shape Switcher, [Crazy Push](091-crazy-push.md), Maze Of Doors, Spin Match, [Climbing Expert](094-climbing-expert.md), [Follow Me](095-follow-me.md), On Fire, Magnet Boy. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 97 at 0x0C3D4B calls **`jackadventure_main` (0x062FC9)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 197 at 0x0C3D59 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **LIFE 03** at the top left, **SCORE 0000** at the top right, **LEVEL 1** at the bottom
  left.
- The scene: a snow-capped ice cliff at the left, a starry night sky, snowy mountains behind, and
  turquoise water with a large spotted whale that spouts a green jet from its blowhole, plus a
  few ice floes to the right.
- Walking off the cliff into the water costs a life (03 → 02 at about frame 1000, then a fade
  and a restart on the cliff; 02 → 01 at about frame 2300).
- The score stayed at 0 and the far side of the water was not reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to move, Up to jump, Down to go down and A to shoot, and describes the
aim as escaping from a strange place.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | jump *(observed: A at frame 400 made the boy jump; Up at frame 300 did nothing)* |
| Up | no visible effect *(observed)* |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

The emulator shows A as jump on this unit, not Up as in the Denver overview. Whether there is
any shooting was not seen.

## Screens and modes

Play starts at once; a fade to black after a life is lost *(observed)*.

## Graphics

*(observed)* Night-time arctic scene in blues and whites with a large whale sprite and a water
spout animation; the hero is a small sprite with a red hood.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 69–82 sample starts per 300 frames throughout. Most started
waves: 0x1E0DB5, 0x1BAE31, 0x1E0A4F.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 1)* `jackadventure_main` (0x062FC9) is the per-frame handler; `jackadventure_init`
(0x062F54) runs on entry (music 0x21); `jackadventure_screen_transitions` (0x062ED7) handles
screen states 0–3; `jackadventure_read_keys` (0x0606A9) reads A, B and the D-pad into 0x160C only
while no event is running ([0x160A] = 0, set by `jackadventure_set_event` 0x06059F) and the test
0x060669 ([0x1669] = 7..9) fails; the event test is `jackadventure_input_allowed` (0x060696), which
five game routines also use. Game
routines have not been named.

## Open questions

- Is the whale a moving platform (its back) or a hazard? Is the spout a lift?
- What scores points?
