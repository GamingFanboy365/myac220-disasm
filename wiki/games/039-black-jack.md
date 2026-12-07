# Black Jack (BLACK JACK)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 39 |
| Program ID | 0x01 (the menu program itself) |
| Flash bank | 0 |
| Menu path | Mini Game → VENTURE, entry 2 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 39` |

Single-player blackjack against a dealer. Like [Boxing](045-boxing.md), Mine and
[Find Fault](038-find-fault.md), it runs inside the menu program (program 0x01) without a bank
switch.

Code entry points *(code, bank 0)*: the menu's screen dispatcher sends screen 39 to 0x0A18B1,
which calls **`blackjack_main` (0x0A4DD1)**, then the battery icon routine, then the frame wait
0x0A6E50 with argument 1 (call at 0x0A18BA).

## Gameplay

*(observed)*

- The player starts with **$500**. A plaque on the table reads "Min: 1 / Max: 2000". The felt
  carries the usual printed rules: blackjack pays 3 to 2, the dealer must draw to 16 and stand on
  17, insurance pays 2 to 1. These are the common casino rules (checked against
  [casino.org](https://www.casino.org/blackjack/rules/) and
  [bicyclecards.com](https://bicyclecards.com/rules/blackjack)).
- Betting: a row of five chips (1, 5, 25, 100, 500) under the table; Left/Right move a yellow ring
  between them and A adds the selected chip to the bet. The bet box (left) goes up and the bank
  box (right) goes down by the same amount.
- B deals: two cards each, the dealer's second card face down. The totals are drawn next to each
  hand (e.g. "10"; soft totals as "5/15").
- Then the action buttons **SPLIT / STAND / HIT / DOUBLE** at the bottom become active. Left/Right
  move a yellow frame between them, A chooses. HIT added a card; a hand over 21 is marked
  "BUSTED". STAND turned the dealer's hole card over and the dealer drew to 17.
- A lost bet is cleared from the bet box; the bank box is not changed again.
- The first deal after a start was the same in every run (player 4 and 6, dealer 6 and a face-down
  K), so the shuffle does not seem to be seeded from anything that varies between emulator runs
  *(observed in four runs; whether real hardware varies was not checked)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | choose a chip while betting; choose SPLIT/STAND/HIT/DOUBLE during a hand *(observed)* |
| A | add the chip / take the chosen action *(observed)* |
| B | deal *(observed)* |
| Up / Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

One table screen *(observed)*. No title, help or end screen was seen in 3 000 frames; what
happens when the bank reaches $0 was not tested.

## Graphics

*(observed)* A casino table seen from the player's seat: green felt with printed rules, a card
shoe at top right, a chip rack at top, and the button and chip bar along the bottom. Cards are
drawn with full pips and face-card pictures.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Sample starts throughout (about 130–160 per 500 frames in the
scripted run, 30 distinct waves), so probably music plus card and chip effects *(inferred)*. With
the emulator build that fixes the song-loop timing, a 2 700-frame run with no input started 73–89
samples per 300 frames from start to end, with no gap *(observed)*. Earlier builds stopped all
sound partway through this game (an emulator bug, since fixed).

## Unused content

None found. INSURANCE is printed on the felt but no insurance prompt was seen (no dealer ace up
was dealt in the runs); SPLIT and DOUBLE were not tried.

## Notes for ports

- Runs in program 0x01 with frame-wait argument 1 *(code)*.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `blackjack_main` | 0x0A4DD1 | per-frame handler (screen 39) |
| `blackjack_init` | 0x0A4C89 | first frame set-up |
| `blackjack_update` | 0x0A4C58 | switch on the state [0x1601] (0–5) |
| [0x1601] | RAM | game state 0–5 (the meaning of each was not mapped) |

## Open questions

- Are SPLIT, DOUBLE and insurance implemented? Does a natural blackjack pay 3 to 2 as printed?
- What happens at $0, and does the shuffle vary on real hardware?
