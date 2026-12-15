# Jumping Eggs (JUMPING EGGS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 219 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → TABLE, entry 16 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 219` |

A timing game in the sky: an egg sits in a nest, nests slide sideways at several heights, and the egg
jumps up into the next nest when the player presses A *(observed)*.

Program 0x41 is shared with 16 other games: [Cake Party](215-cake-party.md), [Cartoon Puzzle](216-cartoon-puzzle.md), [Good Fisherman](218-good-fisherman.md), [Motocross](220-motocross.md), [Open Gold Box](221-open-gold-box.md), [Seize Jewelry](222-seize-jewelry.md), [Super Brick](223-super-brick.md), [X Training](224-x-training.md), [Super Porter](225-super-porter.md), [Gas Station](226-gas-station.md), [Super Pizza](227-super-pizza.md), [Dodgeball](228-dodgeball.md), [Greedy Girl](229-greedy-girl.md), [Panda Labyrinth](230-panda-labyrinth.md), [Beach Volleyball](231-beach-volleyball.md), [Cake Store](232-cake-store.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 219 at 0x08E39C calls **`jumpingeggs_main` (0x07F1EC)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 319 at 0x08E3AA runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "GO!". HUD on a wooden panel at the left: a tray holding about a dozen eggs, **TIME 00:00** counting up,
  **SCORE 0000**.
- Three or four woven nests move left and right across the blue sky at different heights.
- A press made the egg jump straight up. A jump that reached the next nest raised the score to 0010
  (generic run, about frame 1 100); a missed jump let the egg fall, and one egg went from the tray.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives A to jump and the menu key to pause; the aim is to jump at the right moment so the
  egg lands safely in the basket.

*(code, bank 4, tenth pass)*

- Each landing scores 1. After a landing the clouds and baskets scroll down (5 pixels a step, up
  to 0xC8 pixels) and a new egg comes (`jumpingeggs_scroll_world` 0x07EC62,
  `jumpingeggs_update_egg` 0x07E857). Out of eggs: sfx 4, message 0x6B and the ranking.
- *(Eleventh pass.)* **Banner flow** (`jumpingeggs_draw_banner` 0x07ED8F): a banner opens, holds
  16 ticks and closes, then acts on its number [0x1608]: 0x66 starts play, 0x68 shows the ranking,
  0x69 leads to 0x6A and 0x6A back to none, 0x6B to 0x68 (so out of eggs leads to the ranking),
  and 0x6C to 0x66. What banners 0x69, 0x6A and 0x6C show was not seen.

## Controls

| Button | Action |
|--------|--------|
| A | jump *(observed)* |
| B, D-pad | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

GO! → play *(observed)*. Running out of eggs was not reached.

## Graphics

*(observed)* Blue sky with clouds between two wooden side posts; nest and egg sprites; turquoise egg tray.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 219 -f 2400`, no input)* Sample starts per 300 frames: 79, 86, 75, 93, 71, 80, 95, 74;
20 distinct waves; most started: 0x16ACE9, 0x18782D, 0x1874C7. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 4; Gold Miner template)* `jumpingeggs_main` (0x07F1EC) is the per-frame handler;
`jumpingeggs_init` (0x07E3B6) runs on entry (music 4); `jumpingeggs_play_frame` (0x07EEDE) is state
0 of [0x1601]; `jumpingeggs_handle_fade_request` (0x07E5C3) runs fades from [0x1600]. The jump and
tray routines have not been named.

*(code, tenth pass)*

| Routine or RAM | Address | Role |
|---|---|---|
| `jumpingeggs_update_egg` / `jumpingeggs_scroll_world` | 0x07E857 / 0x07EC62 | landing +1, out of eggs → ranking / scroll after a landing |
| `jumpingeggs_draw_banner` | 0x07ED8F | banners: 0x66 play, 0x68 ranking, 0x6B → 0x68, 0x6C → 0x66, 0x69 → 0x6A → none |

## Open questions

- (Answered: an empty tray gives a message and the ranking; after a landing the world scrolls
  down by up to 0xC8 pixels *(code)*.)
