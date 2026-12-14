# FreeCell (FREECELL)

Markers used below: *(observed)* = seen in `myac220emu`; *(code)* = read from the code or RAM,
with addresses; *(inferred)* = a conclusion not checked directly.

## Overview

| | |
|---|---|
| Catalog number | 34 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | none: hidden. No list or carousel entry uses slot 34 (see [the menu's unused content](../menu/unused-content.md#five-hidden-games)) |
| Start it | `myac220emu ROM -c 34` |

A FreeCell solitaire game. Program 0x03 also runs listed games such as Baseball, Table Tennis,
Bowling, Darts, Color Stone and Gobang ([docs/game-list.md](../../docs/game-list.md)), but none
of them is a card game, so there is no listed game to compare it with.

## Gameplay

Standard FreeCell rules *(observed)*: 52 cards dealt face up into eight columns (four of 7 cards,
four of 6), four free cells at top left and four home (foundation) cells at top right. One card
moves at a time; a card can go onto a column card one rank higher of the other colour, into an
empty free cell, onto an empty column, or onto its home cell.

- Aces go to the home cells by themselves, and other cards sometimes do too. Near the end the
  game finishes the rest of the deal on its own *(observed)*.
- A won deal shows "CONGRATULATION" and then starts a new deal *(observed; a scripted solver
  won the first deal after about 16 000 frames)*.
- When the game decides that no move is left it shows "GAME OVER" and a menu. From there a
  deal-number chooser, "CHOOSE A GAME", can be reached *(observed)*.

*(code, bank 0, seventh pass)*

- **Moving runs.** The scripted runs above moved one card at a time, but the code lets one move
  carry a run of cards: at most (empty free cells + 1) × (empty columns + 1), with one empty
  column fewer when the run goes to an empty column (`freecell_max_move_cards` 0x070368). A run
  move was not tried in the emulator. The usual FreeCell rule doubles the limit for each empty
  column, (empty cells + 1) × 2^(empty columns) ([Wikipedia, "FreeCell"](https://en.wikipedia.org/wiki/FreeCell));
  this game adds empty columns linearly instead, so with two or more empty columns it allows
  fewer cards.
- **Automatic moves home.** After each step the game sends a free-cell or column top card home
  on its own only when no card of the other colour two or more ranks lower is still out on the
  table or in a free cell (`freecell_auto_home_safe` 0x070419, `freecell_auto_move_step`
  0x0709CA). This is why aces go home at once but other cards only "sometimes" do.
- **Double press.** A pressed again on the same spot within 0x10 frames clears the selection
  (`freecell_check_double_press` 0x0891AC, *inferred* from the code).
- **Deal chooser.** CHOOSE A GAME edits a five-digit number: Left/Right move the digit cursor,
  Up/Down change the digit (`freecell_edit_deal_number` 0x071816).

**Deal numbers.** The first deal after a cold start is deal 41 *(observed: the chooser showed
00041)*. The 52 cards dealt match the deal that the well-known Microsoft FreeCell numbering gives
for number 41 *(inferred: the deal in RAM was compared with that published formula, which uses the
Microsoft C library generator, state × 214013 + 2531011)*. The menu's own `rand` uses the same
generator ([docs/memory-map.md](../../docs/memory-map.md), RNG state 0x214C). So deal numbers
from this game are probably interchangeable with Microsoft FreeCell deal numbers. Only deal 41
was checked.

**Likely game bug: "GAME OVER" while a home-cell move is still possible.** Seen twice, at about
frame 7260–7320 in two separate scripted runs of deal 41 *(observed)*:

- free cells: 4♣, K♣, K♠, J♣ (all full);
- home cells: 2♣, A♠, 3♥, empty;
- the last move put 6♣ on 7♥, and "GAME OVER" appeared straight away.

The 3♣ was at the bottom of a column at that moment. It could go home on the 2♣, and the 4♣
from a free cell could then follow it. Moving a card to its home cell by hand works in this
game (tested separately), so the move was legal. The no-moves check therefore seems to ignore
moves to the home cells *(observed)*. **Confirmed in the code:** `freecell_no_moves_left`
(bank 0, 0x070ACB) returns "no moves" when no free cell or column is empty and no free-cell or
column card can be stacked on another column's last card (`freecell_can_stack`). It never tests
a move to a home cell. `freecell_check_end` (0x070C12) then sets [0x1621] = −1, which leads to
"GAME OVER" *(code)*.

## Controls

*(observed)*

| Button | Action |
|--------|--------|
| D-pad | moves a hand pointer freely, about 2 pixels per frame |
| A | pick up the card under the hand (it turns yellow); A again on a target puts it there |
| B | no effect in play |
| Back key (port C bit 11) | opens a "paused" box with resume and exit; exit returns to the main menu |
| A on the small blue icon at bottom left | opens the in-game menu: RESUME, UNDO, RESTART, NEW GAME |

In the in-game menu Up/Down move the cursor and A selects. UNDO is greyed and skipped when there is
nothing to undo. B and the Back key do nothing there *(observed)*.

*(code, bank 0, ninth pass)* The menu button is drawn highlighted (frame 1) while the hand is over
it (`freecell_draw_menu_button` 0x0714CD). The menu box opens over 9 frames with sfx 0xD2
(`freecell_draw_menu` 0x071556). Once it is open, option bit 2 of the enabled mask [0x1787] is
cleared when the board is the same as the undo copy (`freecell_board_differs_from_undo` 0x0893F6
compares the columns, free cells and home cells with their copies); that this option is UNDO is
*(inferred)* from the observed greying above. The picked-up card is drawn with palette 5, the
highlight seen as yellow (`freecell_draw_selected_card` 0x071AF3).

## Screens and modes

1. Deal screen, play starts at once *(observed)*.
2. In-game menu (blue icon): RESUME / UNDO / RESTART / NEW GAME.
3. Pause box (Back key): resume / exit. Exit relaunched the menu
   (`bank 0 -> 0 … game=0000` in the log, frame 558 in a test run).
4. "CONGRATULATION" after a win, then a new deal.
5. "GAME OVER" menu, leading to the "CHOOSE A GAME" deal-number screen (five digits).

## Graphics

*(observed)* A dark blue background with light curved lines. Eight free/home cell frames as dark
translucent boxes across the top. Full-size card faces with corner rank and suit, court cards with
pictures, and a white glove as the hand pointer. A small blue square icon at bottom left opens
the menu.

## Sound

Sound plays through the whole game *(observed: the recorded audio is never silent)*, so there is
probably background music *(inferred)*. Separate move sounds were not checked, and the music has
not been identified.

## Unused content

None found inside the game. The game itself is unused: see [the menu's unused content](../menu/unused-content.md#five-hidden-games).

## Notes for ports

- Board in RAM *(code, found by watching RAM during play)*: column i (0–7) at 0x1798 + 21 × i,
  bottom card last, ended by 0xFFFF. Free cells at 0x1788–0x178B, home cells at 0x1790–0x1793
  (top card of each, or 0xFFFF). A card is rank × 4 + suit, with rank 0 = ace and suits in the
  order clubs, diamonds, hearts, spades (0–3). Hand pointer position at 0x1614/0x1615.
- Click positions that worked for a script: column i at x = 32 + 37 × i, card n (from 1) at
  y = 75 + 13 × (n − 1); free cell i at (30 + 35 × i, 30); home cell i at (182 + 35 × i, 30)
  *(observed)*.
- If a port fixes the no-moves check (`freecell_no_moves_left`, 0x070ACB), it should also count
  moves to the home cells.
- Long scripted runs need an emulator fix. With the current `src/main_emu.c` the trace-history
  index (`hist_pos`, a signed `int`) overflows after about 2^31 instructions, around frame 5300.
  It then writes outside its buffer, and a FreeCell run with input crashed (segfault) there. The
  runs above used a private copy with that index made unsigned.

## Open questions

- How is the first deal number (41) chosen, and which five-digit numbers the chooser accepts
  (it edits five decimal digits *(code)*)?
- Whether moving a run of cards works in play as the code allows (not tried).
- Does UNDO keep more than one step?
