# Super Memory (SUPER MEMORY)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 16 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | Mini Game → VENTURE, entry 1 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 16` |

A card-memory game: a small grid of picture cards is shown face up for a few seconds, turned
face down, and the player then has to find matching cards. Program 0x03 also runs Baseball,
Bowling, Table Tennis, Darts, Basketball, Color Stone, Gobang, Sub Warfare, Up Stairs and the
hidden [FreeCell](034-freecell.md); they share the program's support code, not the game logic
*(inferred)*.

Code entry points *(code, bank 0)*: the menu's screen dispatcher sends screen 16 to 0x0A16E2,
which calls **`supermemory_main` (0x04C441)**, then the battery icon routine, then the frame wait
0x0A6E50 with argument 1 (call at 0x0A16EE).

## Gameplay

*(observed)*

- "LEVEL 1" banner, then six cards (two rows of three) are shown face up while a count in the
  bottom-right corner runs down from 03. Then the cards are turned over: the top row shows
  pink backs, the bottom row teal backs.
- A white cursor frame sits on the bottom row. Cards on the top row turn over one at a time; when
  a pick was right, the pair of columns disappeared and the grid shrank (3×2 → 2×2).
- The HUD shows "LEVEL 01" and six hearts (three red, three blue). In the scripted run the red
  hearts emptied half a heart at a time while A was being pressed on the same card, and "GAME
  OVER" followed when all were gone (about frame 1 600). With no input after the start, the hearts
  did not change in 3 000 frames, so they are not a timer: they are probably lost on wrong picks
  *(inferred)*.
- After "GAME OVER" the game returned to the main menu carousel (frame 1 727 in the log).

### Pairs and hearts

*(code, bank 0, ninth pass)*

- After two picks `supermemory_update_cards` (0x04E63D) compares the two cards' pictures. The
  same picture: sfx 0xA2, and after a short wait both cards leave the table; when no card is
  left, message 2 (level done) is shown. Different pictures: sfx 0x46, one miss, and both cards
  turn back.
- **A wrong pair costs half a heart.** Record word +6 holds the misses left; it starts at 6
  *(observed: `MYAC_WATCH=1606` shows 6 at the start, then 5, 4 … 0 one per wrong pair)*. At 0,
  message 3 (GAME OVER) is shown. The six heart icons draw that count two misses per heart: a
  full heart for each two misses left, a half heart for an odd one, an empty heart for the rest
  (`supermemory_draw_hearts` 0x04E3A4). So 6 misses left are three full and three empty hearts;
  that the "blue" hearts seen at the start are the empty ones is *(inferred)*.

Which cards may be picked together (top row against bottom row, or any two) was not determined;
the code only compares the pictures of the two picks.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the cursor along the bottom row *(observed)* |
| A | pick the card under the cursor *(observed)* |
| B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box "paused" with **resume** / **exit**. Resume continues; exit returns to the main menu (frame 1 078 in the log) *(observed)* |

## Screens and modes

LEVEL 1 banner → memorise (count 03) → play → GAME OVER → main menu *(observed)*. Level 2 was not
reached.

## Graphics

*(observed)* A green felt background with a faint swirl pattern and the outline of a cartoon
figure, inside a gold and grey frame with green gems on the sides. The card faces are cartoon
heads (a boy with a blue cap, a purple helmet, an orange face with goggles, and others).

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Sample starts all through play (55–108 per 500 frames, 48
distinct waves in the 3 000-frame run), so there is probably background music plus effects
*(inferred)*.

## Unused content

None found.

## Notes for ports

- Logic paced by the shared frame wait with argument 1 *(code)*.
- All game RAM is one record addressed through the pointer [0x217E] = 0x1600 (offsets below are
  from 0x1600) *(code, bank 0, `supermemory_init_vars` 0x04C481)*. Two card layout routines exist
  (0x04C7E8 and 0x04CBE5), chosen by record word +0xA (`supermemory_layout_cards` 0x04C7CE); this
  may be how the grid changes between levels *(inferred)*.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `supermemory_main` | 0x04C441 | per-frame handler (screen 16) |
| `supermemory_init_vars` | 0x04C481 | record set-up, 28-entry card pointer table at +0x115 |
| `supermemory_update` | 0x04F900 | state +7 = 0 level set-up, else play logic 0x04DCFA |
| `supermemory_layout_cards` | 0x04C7CE | one of two layouts by +0xA |
| `supermemory_update_cards` | 0x04E63D | cards: animation, drawing, pair check (sfx 0xA2 match / 0x46 miss) |
| `supermemory_draw_hearts` | 0x04E3A4 | six heart icons, two misses per heart |
| 0x1600 +6 | RAM | misses left (starts at 6) |
| 0x1600 +0x183 | RAM | cards left on the table |
| `supermemory_start_message` | 0x04F516 | message n, state +7 = 4 |
| `supermemory_queue_sfx` / `supermemory_play_queued_sfx` | 0x04F96F / 0x04F9F7 | six-channel sound queue |
| 0x1600 +5 | RAM | level |
| 0x1600 +7 | RAM | game state (0 set-up, 4 message) |
| 0x1600 +0xA | RAM | card layout selector |
| 0x1600 +0x17F / +0x180 | RAM | message timer / message number |
| 0x1600 +0x185.. | RAM | sound queue (busy, pending +0x18B, timer +0x191, id +0x197) |
- When started with `-c`, both "GAME OVER" and the pause box's exit go to the main menu carousel,
  not back to the VENTURE list *(observed)*. Whether the real menu path returns to the list was
  not checked.

## Open questions

- Which cards may be picked together (the code compares the pictures of the two picks).
  (Answered: a wrong pair costs half a heart, six misses in all *(code, observed)*.)
- How many levels there are and how the grid grows.
