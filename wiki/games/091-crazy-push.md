# Crazy Push

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 91 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → SPORT, entry 9 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 91` |

A four-player push-out game on an ice floe: the player (1P) and three computer characters
shove each other, pick up items, and try to knock the others into the water *(observed)*.

Program 0x13 is shared with 13 other games: [Crossing](084-crossing.md), [Table Football](085-table-football.md), [Archery](086-archery.md), Color Bead Loops, [Soda Pop](088-soda-pop.md), Shape Switcher, Maze Of Doors, Spin Match, [Climbing Expert](094-climbing-expert.md), [Follow Me](095-follow-me.md), [On Fire](096-on-fire.md), [Jack Adventure](097-jack-adventure.md), Magnet Boy. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 91 at 0x0C3CC7 calls **`crazypush_main` (0x027CCF)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 191 at 0x0C3CD5 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "ROUND 1". HUD: in each corner a round portrait with a name (**1P** top left, **COM 1** top
  right, **COM 2** bottom left, **COM 3** bottom right) and three hearts; **ROUND 1** and a clock
  **02:50** counting down at the top centre.
- The four characters (the player's in green, the computer ones in blue overalls) slide on a
  snowy ice sheet surrounded by deep blue water.
- Items appear on the ice: a round icon with a hammer, one with a letter, a heart. An item picked
  up is shown next to that character's portrait.
- A character pushed into the water loses a heart (its hearts turn from red to blue) and returns.
  By frame 1900 the player had lost all three hearts and was out of play; the computer characters
  went on.
- The clock runs at about real time (02:50 at frame 100, 02:09 at frame 2600). The end of the
  round was not reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to use an item, and describes four clowns in a free-for-all
fighting over random items; the last one left wins.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move / push *(observed)* |
| A | use the item held *(from the Denver overview; not isolated)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

ROUND 1 → play *(observed)*. What happens when the player is out (spectate, game over) was only
partly seen: play continued without the player.

## Graphics

*(observed)* A white ice sheet with soft blue shadows inside a dark blue water frame with
sparkles; gold-framed portraits in the corners; small cartoon character sprites with shadows.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 91 -f 2700`)* 84–109 sample starts per 300 frames over
the whole run (86, 88, 94, 104, 109, 104, 105, 94, 84). An earlier emulator build lost the music
when a song looped, at about frame 2100 here; that is fixed ([docs/spu.md](../../docs/spu.md) §7).
Wave 0x1AD565 started most often (345 times in the earlier run).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `crazypush_main` / `crazypush_init` | 0x027CCF / 0x027C5A | per-frame handler / set-up on entry (music 0x1B) |
| `crazypush_screen_transitions` | 0x027BE2 | screen states 0–3 (fade in, fade out, leave) |
| `crazypush_read_keys` / `crazypush_input_allowed` | 0x024876 / 0x02485D | keys into 0x1610, only in play ([0x1601] = 1) and while [0x1723] is 0; seven game routines use the same test |
| `crazypush_load_palettes` | 0x0248B9 | palette sets by [0x1604] |
| `crazypush_next_sfx_channel` | 0x027BC2 | rotates the sound channel 0–3 |
| [0x1601] | RAM | screen state (1 = play) |

## Open questions

- How many rounds are there, and who wins when the clock runs out?
- What does each item do?
