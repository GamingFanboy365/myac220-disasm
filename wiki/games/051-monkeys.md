# Monkeys (MONKEYS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 51 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 8 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 51` |

A feeding game in the jungle: three monkeys sit on branches of the left-hand tree, and the player's
monkey climbs the right-hand tree and shoots bananas across to them *(observed)*.

Program 0x21 is shared with 13 other games: [Homeward Journey](031-homeward-journey.md), [Bubble Destroyer](032-bubble-destroyer.md), [Hare Fighter](033-hare-fighter.md), [Balloon Shooting](036-balloon-shooting.md), [Parking Lot](046-parking-lot.md), [Dogs](047-dogs.md), [Maze Combination](048-maze-combination.md), [Precipice](049-precipice.md), [Minibee](053-minibee.md), [Rolling Box](054-rolling-box.md), [Cartoon Match](055-cartoon-match.md), [Pool Party](243-pool-party.md), [Pirate Landing](255-pirate-landing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 51 at 0x080250 calls **`monkeys_main` (0x05ED29)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 1: game logic runs every frame (60 times a second).
- The twin case 151 at 0x08025E runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1" banner. HUD: a heart counter **= 000** at the top.
- On the left: a brown, a blue and a yellow monkey on three branches. Flames appear over their heads
  after a while (they grow angry *(inferred)*).
- On the right: the player's monkey in a blue spotted suit holds a horn and climbs up and down the trunk.
  A fires a projectile to the left. Bananas fall through the middle.
- In the scripted run a red heart floated across and the counter rose to 001, then 002.
- With no input the run ended with "GAME OVER" (about frame 1 100) and the main menu by frame 1 300.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the arrow keys to move and A to shoot; the aim is to get a banana into each monkey's
  mouth before it gets angry.

## Controls

| Button | Action |
|--------|--------|
| Up / Down | climb *(observed)* |
| A | shoot *(observed)* |
| Left / Right, B | no effect seen alone *(observed)* |
| A + B held together | skips the level *(code, confirmed in the emulator; see Unused content)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

LEVEL 1 → play → GAME OVER → main menu *(observed)*.

In code the state [0x1601] is 0 LEVEL banner (3 × 60 frames), 1 play, 2 level clear, 3 game over
(then the menu) and 4 final message (then the menu). After level 6 the level clear leads to the
final message: there are **6 levels** *(code, bank 2, `monkeys_msg_level_clear` 0x05EFD3)*.

## Graphics

*(observed)* Dense green jungle, two tall golden tree trunks with vines; cartoon monkeys; banana sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 51 -f 2400`, no input)* Sample starts per 300 frames: 96, 156, 118, 123, 79, 96, 104, 119;
31 distinct waves; most started: 0x150DD1, 0x18FED2, 0x13AE39. Frames after about 1 300 of this count are the main menu. No drop-out.

## Unused content

**Level-skip combination:** holding A and B together skips to the next level *(code, bank 2;
confirmed in the emulator)*. It is not mentioned on screen, so it is probably a leftover
developer shortcut *(inferred)*. Nothing else was found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08), which re-found this combination by itself.

## Notes for ports

- Logic every frame (wait argument 1) *(code)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `monkeys_main` | 0x05ED29 | per-frame handler |
| `monkeys_level_banner` | 0x05EF55 | state 0 |
| `monkeys_play` / `monkeys_update` | 0x05EF47 / 0x05F366 | state 1: monkeys, bananas, shots, drawing |
| `monkeys_read_input` | 0x05F210 | Up/Down climb, A shoot, A+B level skip |
| `monkeys_msg_level_clear` | 0x05EFD3 | state 2; after level 6 → state 4 |
| `monkeys_msg_gameover_then_exit` | 0x05F064 | state 3 |
| `monkeys_draw_heart_counter` | 0x05FEF9 | heart counter HUD |
| [0x1601] | RAM | state 0–4 |
| [0x1630] | RAM | heart counter |
| [0x1653] | RAM | level, 0-based (6 levels) |

## Open questions

- How the angry state leads to game over; what the heart counter is for.
