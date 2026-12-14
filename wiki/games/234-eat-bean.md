# Eat Bean (EAT BEAN)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 234 |
| Program ID | 0x22 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 19 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 234` |

A maze-eating game: a blue ball creature runs through a maze of coloured blocks eating dots and fruit
while bugs chase it *(observed)*. The scheme is that of Namco's Pac-Man (1980), where the player clears a
maze of dots while ghosts pursue him (checked with a web search:
[Wikipedia, "Pac-Man"](https://en.wikipedia.org/wiki/Pac-Man)); no link between the two was checked.

Program 0x22 is shared with 7 other games: [Chess](233-chess.md), [Tanks PK](262-tanks-pk.md), [Palace Guardian](263-palace-guardian.md), [Nimble Stone](264-nimble-stone.md), [Space Sword](265-space-sword.md), [Bombman](266-bombman.md), [Save The Fallen](267-save-the-fallen.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 234 at 0x0802BE calls **`eatbean_main` (0x058AA0)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 334 at 0x0802CC runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "STAGE 1". HUD: a gift box with **3** (top left), a clock **02:00** counting down, **LIFE** with three
  icons and **SCORE 00000** (top right).
- The maze is made of red, blue and orange blocks on grass; its paths hold small dots and fruit
  (strawberries, grapes, apples, pears and others). Red bug enemies walk the paths.
- Right held moved the creature along the top row and the score rose as it ate (00010, 00020, 00090 …).
- "POWER UP" text and white rings around the creature or an enemy were seen *(observed)*. The gift
  count dropped from 3 to 2 early in the scripted run *(observed)*. The code shows why: B (key code 7,
  newly pressed) spends one gift when the count [0x161C] is above 0 and no gift is running — sound
  0x4A, gift-box animation, and palette set 0x54 for 300 logic ticks (10 s), after which palette set
  0x42 returns *(code, bank 2, 0x058405–0x058459)*. What the gift does to the creature or the bugs
  beyond the colour change was not traced.
- *(code, bank 2)* A bean is worth 10 points (sfx 0x0B) and a fruit 50. An eaten fruit's spot grows
  a new random fruit (one of five kinds, sprites 0x67–0x73) after 300 logic ticks
  (`eatbean_bean_cell` 0x057B46, `eatbean_fruit_cell` 0x057C02). This fits the observed score steps
  of 10.
- *(code)* Every 5 000 points of a bonus counter (0x1617/0x1618) earn one more gift (sfx 0x3B)
  (`eatbean_check_gift_bonus` 0x05781F).
- *(code)* Hazard cells (sprite 0x66) stun the creature and turn it back, with sfx 0x46; the hazard
  is then cleared. The stun sets [0x1958] = 1 (`eatbean_hazard_cell` 0x057DCF).
- *(code)* On some stages the creature can leave by the left or right edge (fixed rows per stage)
  and come back at the other side (`eatbean_edge_warp` 0x058226).
- Six stages: when no maze cell holds a bean, the stage is cleared; after stage 6 a final message
  is shown and the game exits *(code, `eatbean_update_maze` 0x0580E3, `eatbean_phase_messages`
  0x05898C)*.
- The clock starts at 120 s each stage and counts one second per 30 logic ticks; at 0 the "time up"
  message is shown and the game ends *(code, `eatbean_tick_timer` 0x0588F3)*.
- With no input the creature lost its lives; "GAME OVER" showed at about frame 1 600 and the main menu
  at about 1 700.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move *(observed)* |
| A | no effect seen *(observed)* |
| B | spends a gift (see Gameplay) *(code)*; earlier play noted no effect from B, but the gift count did drop in that run |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

STAGE 1 → play → GAME OVER → main menu *(observed)*. In code the phase variable [0x1608] is 0 during
play and 100 + n for the messages: 100 STAGE banner (88 ticks), 101 stage clear, 102 all stages done,
103 time up, 104 lose *(code, `eatbean_phase_messages` 0x05898C)*.

## Graphics

*(observed)* Top-down maze of glossy toy-brick blocks on a grass background; small fruit sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 234 -f 2400`, no input)* Sample starts per 300 frames: 52, 67, 48, 54, 57, 67, 85, 112;
27 distinct waves; most started: 0x12C713, 0x18FED2, 0x16B4F0. The last counts (from about frame 1 700) are the main menu. No drop-out.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `eatbean_main` | 0x058AA0 | per-frame handler |
| `eatbean_stage_setup` / `eatbean_stage_load` | 0x07EFDE / 0x07EBB3 | per-stage set-up: clock, maze maps, player and enemies |
| `eatbean_read_input` | 0x0582C4 | D-pad steering, B gift |
| `eatbean_update_maze` | 0x0580E3 | walks the maze, detects stage clear |
| `eatbean_tick_timer` | 0x0588F3 | one-second clock |
| `eatbean_bean_cell` / `eatbean_fruit_cell` / `eatbean_hazard_cell` | 0x057B46 / 0x057C02 / 0x057DCF | bean +10; fruit +50 and regrowth after 300 ticks; hazard stun |
| `eatbean_check_gift_bonus` | 0x05781F | one gift per 5 000 bonus points |
| `eatbean_edge_warp` | 0x058226 | side exits wrap round |
| `eatbean_phase_messages` | 0x05898C | banners and end messages |
| [0x1601] | RAM | 0 playing, 1 exit |
| [0x1602] / [0x1603] | RAM | clock in seconds (120 at start) / tick counter |
| [0x1604] | RAM | stage (6 in all) |
| [0x1608] | RAM | phase: 0 play, 100–104 messages |
| [0x160D]–[0x1616] | RAM | score digits |
| [0x161B] | RAM | lives |
| [0x161C] / [0x161D] | RAM | gifts left / gift timer (300 ticks) |
| 0x1622 | RAM | maze, 13 × 21 cells, row stride 0x15; value 2 = bean |
| 0x195A–0x196C | RAM | player position, direction, step |

## Open questions

- What a gift does besides the palette change, and what POWER UP does (the 300-tick timer at
  0x1958 is read by the input routine; a hazard sets the same word to 1 *(code, 0x057DCF)*). Time-out at 00:00 ends the game *(code; answered above)*.
