# Fruit Family (FRUIT FAMILY)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 241 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 21 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 241` |

A tile-matching game with fruit pictures, laid out in stacks like mahjong tiles; matching pairs are
removed *(observed layout; the rule is from the Denver list)*. The Denver list compares it with Shanghai
mahjong; mahjong solitaire is played by removing matching pairs of free tiles until the board is empty
(checked with a web search: [Wikipedia, "Mahjong solitaire"](https://en.wikipedia.org/wiki/Mahjong_solitaire)).

Program 0x23 is shared with 10 other games: [Spring Mice](235-spring-mice.md), [Rope Skipping](236-rope-skipping.md), [Link Water Pipe](237-link-water-pipe.md), [Classic Tangram](238-classic-tangram.md), [Brain Age Test](239-brain-age-test.md), [Block Construction](240-block-construction.md), [Flag Match](242-flag-match.md), [Wonderful Pompon](244-wonderful-pompon.md), [Trampoline](253-trampoline.md), [Fishing](254-fishing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 241 at 0x080358 calls **`fruitfamily_main` (0x085E37)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 341 at 0x080366 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "START!!". The board shows two stacked blocks of cream tiles with fruit (grapes, melons, strawberries,
  apples, bananas, lemons, cherries) and a few single tiles between them.
- A pink magic wand is the cursor; it moves slowly with the D-pad. A tile was later drawn
  highlighted (a selection *(inferred)*). No pair was removed in the scripted runs and the score stayed 00000.
- HUD along the bottom: a magnet icon, a rocket icon (tools *(inferred)*), **Lv 1**, **Score 00000**.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad, A to confirm and B to use a tool; two tiles with the same picture are
  removed, and all must go within a time limit.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the wand *(observed)* |
| A | select a tile, per the Denver list *(a highlight was seen, not isolated)* |
| B | use a tool, per the Denver list; no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

START!! → play *(observed)*. No time display was found; level end was not reached.

## Graphics

*(observed)* A wooden frame with vines and flowers around a dark star-patterned board; a cartoon snail at the bottom left.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 241 -f 2400`, no input)* Sample starts per 300 frames: 92, 89, 92, 84, 91, 91, 105, 86;
15 distinct waves; most started: 0x13BBD9, 0x13B8D5, 0x136037. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- Which tiles count as free; what the two tools do; where the time limit is shown.
