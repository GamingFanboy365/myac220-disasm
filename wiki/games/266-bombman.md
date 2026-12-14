# Bombman (BOMBMAN)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 266 |
| Program ID | 0x22 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 24 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 266` |

A bomb-laying duel in an arena: the player and a computer opponent each drop bombs among bushes and
crates, blowing up bushes and each other *(observed)*. This is the scheme of Hudson Soft's Bomberman
series, where bombs explode in a cross after a delay and clear soft blocks and enemies (checked with a web
search: [Wikipedia, "Bomberman"](https://en.wikipedia.org/wiki/Bomberman)); no link between the two was
checked.

Program 0x22 is shared with 7 other games: [Chess](233-chess.md), [Eat Bean](234-eat-bean.md), [Tanks PK](262-tanks-pk.md), [Palace Guardian](263-palace-guardian.md), [Nimble Stone](264-nimble-stone.md), [Space Sword](265-space-sword.md), [Save The Fallen](267-save-the-fallen.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 266 at 0x080443 calls **`bombman_main` (0x04A568)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 366 at 0x080451 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **PLAYER** with three red head icons (top left), **COMPUTER** with three cyan head icons (top
  right).
- The arena is sand with rows of green bushes, flower crates, tyres and TNT barrels. Bushes are destroyed
  by blasts; a bubble with a purple item appeared where one was destroyed.
- The computer character moves and lays bombs without input: in a 2 400-frame run with no input it
  cleared most of the bushes, while the player stayed in the top left corner and was not hit.
- In the generic run the player lost a round ("YOU LOSE!", about frame 400), then another, and "GAME OVER"
  showed at about frame 1 500 after the third. Each round used new character colours (red vs. green,
  yellow vs. purple).
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to set a bomb; it compares the game with "bubble hall" games.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move *(observed)* |
| A | set a bomb, per the Denver list; the input routine lays a bomb on A newly pressed (key code 6) *(code, `bombman_read_input` 0x0496B3)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

Round → YOU LOSE! → next round … → GAME OVER *(observed)*. A won round was not seen.

The match rules from the code *(code, bank 2, `bombman_msg_win_wait` 0x071438,
`bombman_msg_lose_wait` 0x0714AE)*: each head icon is one round. The player's round wins are counted
in [0x1604] (the COMPUTER heads show 3 − [0x1604]) and the computer's in [0x1605] (the PLAYER heads
show 3 − [0x1605]). Three round wins by the player clear the stage; there are **3 stages** (arenas,
[0x1606]), and after the third a final message ends the game. Three round wins by the computer end
it with GAME OVER. The state [0x1600] is 0 stage start, 1 play, 2 messages (sub-state [0x1601]),
4 next round.

### Bombs and items *(code, bank 2, eighth pass)*

- Each side has one bomb out at a time; its blast reaches **one cell** up, down, left and right
  (`bombman_bomb_explode` 0x04882C, `bombman_blast_hits_objects` 0x048656). The arena is 8 rows
  × 12 columns of 24-px cells.
- **Items.** An item appears on a random free cell and stays 240 frames
  (`bombman_spawn_item` 0x048117). The kind is drawn from a random 0–99: up to 32 kind 0xB, up to
  65 kind 0xC, else kind 0xE. A character within 9 px takes it (sfx 0x3B;
  `bombman_item_pickup` 0x04835A):

  | Kind | Effect |
  |---|---|
  | 0xB | stops the other side (the computer waits 90 frames); lasts 80 frames |
  | 0xC | shield, 240 frames |
  | 0xD | bigger blast, two cells each way, 240 frames: handled but never spawned (see Unused content) |
  | 0xE | speed 4 instead of 2, 240 frames |

  *(Observed: in a 6 000-frame run with Left held from frame 300, the item kind [0x162C] was
  written with a kind six times, always at 0x0482E6 in `bombman_spawn_item`: 0xC, 0xC, 0xB, 0xE, 0xE, 0xC at
  frames 340–5 897, about 1 080 frames apart; never 0xD.)*

## Graphics

*(observed)* Sandy arena seen from above inside a stone wall; round bush sprites; explosion sprites; small helmeted characters.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 266 -f 2400`, no input)* Sample starts per 300 frames: 100, 102, 102, 98, 93, 98, 93, 97;
18 distinct waves; most started: 0x149CDB, 0x150DD1, 0x12D4F1. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).
The eighth naming pass found a **bigger-blast item** (kind 0xD) that the pick-up and the bomb
code handle but the item spawner never chooses; see
[unused content](../unused-content-games.md#bombman-a-bigger-blast-item-that-never-appears-bank-2).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.
- Arena layouts are chosen from tables at 0xB8D4, 0xB934, 0xB994, … by stage and rounds played
  *(code, `bombman_select_arena_layout` 0x049169)*. Up to 96 arena objects of 0x11 words each live at 0x16C1.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `bombman_main` | 0x04A568 | per-frame handler |
| `bombman_round_reset` | 0x0491EB | clears round variables and arena objects, places characters |
| `bombman_read_input` | 0x0496B3 | D-pad moves, A lays a bomb |
| `bombman_spawn_item` / `bombman_item_pickup` | 0x048117 / 0x04835A | item on a free cell (kinds 0xB, 0xC, 0xE) / its effect |
| `bombman_bomb_explode` / `bombman_blast_hits_objects` | 0x04882C / 0x048656 | blast one cell each way (two with item 0xD) |
| [0x162C] / [0x162E] / [0x162F] | RAM | item kind / item life (240) / effect time |
| `bombman_update_item_timer` | 0x048035 | counts the item effect down ([0x162F]; power-up time *(inferred)*) |
| `bombman_round_end_countdown` | 0x04A539 | round result: [0x1628] 0 win, 1 lose |
| `bombman_message_state` | 0x07162C | state 2: banners and results |
| [0x1600] | RAM | state |
| [0x1601] | RAM | message sub-state (0–7, 10, 11) |
| [0x1604] / [0x1605] | RAM | rounds won by the player / by the computer |
| [0x1606] | RAM | stage 0–2 |
| 0x169F | RAM | two characters, 0x11 words each |
| 0x16C1 | RAM | 96 arena objects |

## Open questions

- What the items look like (kinds 0xB, 0xC, 0xE are now known in code, see above). Rounds: three won rounds clear a stage, three stages win the game *(code; see above)*.
