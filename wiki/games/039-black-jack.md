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
  K) *(observed in four runs)*. The code explains it: before each card `blackjack_draw_card`
  (0x065A24) throws away ([0x2044] mod 10) results of rand(52), where [0x2044] is the frame
  counter, so the deal depends on the frame at which the cards are drawn *(code)*. Runs that
  deal at the same frame get the same cards; a person pressing B at a different moment gets
  different ones *(inferred)*.

### Rules

*(code, bank 0, sixth pass)*

- **Shoe.** Ten decks: `blackjack_new_shoe` (0x065816) sets each of the 52 cards of the table at
  0x163A to the mask 0x3FF, ten copies each. A card is picked with rand(52) among those that still
  have a copy (up to 100 tries). After each round `blackjack_state_next_round` (0x067F8C)
  reshuffles when 9 or fewer cards are left (`blackjack_cards_left` 0x0658BC).
- **Money** is kept ×10 (the bank starts at 5000 = $500). The chips are 1, 5, 25, 100 and 500
  (table 0x9902); Left/Right skip chips the bank cannot cover. A adds the chip while the bet is
  under $2000, the table limit printed on the plaque (`blackjack_bet_input` 0x06602D).
- **Totals.** Ranks above 9 count 10; an ace also counts 11 in a second, soft total
  (`blackjack_hand_total` 0x065AF3). A hand over 21 is bust. A sound is played for each total
  from 2 to 21 (table 0x9914; that it is a spoken total is *(inferred)*).
- **Actions.** SPLIT, STAND, HIT and DOUBLE are all implemented (`blackjack_do_action` 0x067208):
  DOUBLE doubles the bet; SPLIT plays two hands, drawn side by side, each with its own bet.
  Which case is which button is *(inferred)* from the button order. Only usable buttons are lit
  (`blackjack_update_action_buttons` 0x06B656).
- *(Ninth pass, code.)* **Split** moves hand 1's second card to hand 2 and takes a second bet,
  equal to the first, from the bank (`blackjack_split` 0x0679B8). **After a hit**, a total of 21
  makes the hand stand by itself; a bust marks the hand (sprite 0xD3, sfx 0xE0); otherwise the
  turn goes on (`blackjack_after_hit` 0x066BAC, the same for hand 2 after a split). **After a
  double** the hand ends after its one card (`blackjack_after_double` 0x066EC2).
- **Dealer.** Turns the hole card and draws while below 17 (`blackjack_dealer_turn` 0x066367).
- *(Ninth pass, code.)* **Resolution order** (`blackjack_resolve_round` 0x0665D2): a dealer bust
  first (sfx 0xE0), then a dealer blackjack (sfx 0xDF), else each hand's total against the
  dealer's.
- **Payout** (`blackjack_settle` 0x067CE5): a won hand pays ×2 (the bet back plus as much), a
  **blackjack ×2.5, i.e. 3 to 2 as printed**, a push returns the bet, a lost hand nothing.
- **Game over.** After the cards are collected, a bank of 9 units or less (under $1) leads to
  state 4: sfx 0x13, a blinking **GAME OVER** for 160 frames, then a fade and an exit through
  catalog 139 (catalog + 100) (`blackjack_clear_table` 0x067F17, `blackjack_state_game_over`
  0x068078). With `MYAC_POKE="1600=0@300;1601=4@300"` the GAME OVER picture appears over the
  table *(observed)*.
- **States** [0x1601]: 0 betting, 1 deal, 2 play, 3 next round, 4 game over, 5 an ending that
  nothing sets (see Unused content). Each state steps through sub-states [0x1604] held in 0xB-word
  records; sub-state 4 is the one that waits for input.


## Controls

| Button | Action |
|--------|--------|
| Left / Right | choose a chip while betting (chips the bank cannot cover are skipped *(code)*); choose SPLIT/STAND/HIT/DOUBLE during a hand *(observed)* |
| A | add the chip / take the chosen action *(observed)* |
| B | deal *(observed)* |
| Up / Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

One table screen *(observed)*. No title, help or end screen was seen in 3 000 frames. When the
bank falls under $1 the game shows GAME OVER and leaves *(code; the picture observed with a
poke)*. In a 5 000-frame run with A and B pressed every 60 frames the state took only the values
0–3 *(observed with `MYAC_WATCH=1601`)*.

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

**An unused "finished the game" ending.** State 5 of [0x1601] (`blackjack_state_5` 0x0680D9) is a
copy of the game-over state with sprite 0x7E frame 1 instead of frame 0: sfx 0x13, the picture
blinking for 160 frames, then the fade and the exit. No code sets [0x1601] to 5: the only stores
to it in the Black Jack code write 0, 1, 2, 3 and 4 (0x0A4B6C, 0x067B1C, 0x067C83, 0x067F80,
0x067F78, 0x06803C) *(code)*. Poked with `MYAC_POKE="1600=0@300;1601=5@300" myac220emu ROM -c 39`,
it shows **"CONGRATULATIONS! YOU'VE FINISHED THE GAME!"** in large yellow letters over the table,
then fades out *(observed)*. ([0x1600] is the state's frame counter; without resetting it the
state ends at once.) Nothing in the shipped game can reach it; a win condition, perhaps for a
large bank, seems to have been dropped *(inferred)*. Listed in
[unused-content-games.md](../unused-content-games.md#black-jack-an-unused-congratulations-ending-bank-0).

INSURANCE is printed on the felt but no insurance prompt was seen (no dealer ace up was dealt
in the runs), and the sixth-pass routines include none *(code)*.

## Notes for ports

- Runs in program 0x01 with frame-wait argument 1 *(code)*.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `blackjack_main` | 0x0A4DD1 | per-frame handler (screen 39) |
| `blackjack_init` | 0x0A4C89 | first frame set-up |
| `blackjack_update` | 0x0A4C58 | switch on the state [0x1601] (0–5) |
| `blackjack_reset_vars` | 0x0A4B5B | state 0, bank 5000 ($500) |
| `blackjack_read_input` / `_read_bet_keys` / `_read_play_keys` | 0x0A7364 / 0x0A72FC / 0x0A7336 | command [0x1611]: 1 Left, 2 Right, 3 A, 4 B (B only while betting) |
| `blackjack_state_bet` / `blackjack_bet_input` | 0x067AD5 / 0x06602D | state 0: chips and bet, B deals |
| `blackjack_next_chip` / `_prev_chip` / `_fit_chip` / `_add_bet` | 0x065E63 / 0x065EE9 / 0x065F95 / 0x066176 | chip choice and bet |
| `blackjack_state_deal` | 0x067B28 | state 1: two cards each |
| `blackjack_state_play` | 0x067C92 | state 2: player turn, dealer turn, clearing the table |
| `blackjack_player_turn` / `blackjack_action_input` / `blackjack_do_action` | 0x0669A8 / 0x0670F8 / 0x067208 | SPLIT / STAND / HIT / DOUBLE |
| `blackjack_hit` / `blackjack_hand_total` / `blackjack_say_total` | 0x0673E3 / 0x065AF3 / 0x06813A | draw a card; hard and soft totals; total sound |
| `blackjack_dealer_turn` / `blackjack_settle` | 0x066367 / 0x067CE5 | dealer draws below 17; payouts |
| `blackjack_split` | 0x0679B8 | hand 1's second card to hand 2, second equal bet |
| `blackjack_after_hit` / `blackjack_after_double` | 0x066BAC / 0x066EC2 | 21 stands by itself, bust / a double ends the hand |
| `blackjack_resolve_round` | 0x0665D2 | dealer bust, dealer blackjack, then totals compared |
| `blackjack_clear_table` / `blackjack_state_next_round` | 0x067F17 / 0x067F8C | collect cards; reshuffle at 9 cards or fewer |
| `blackjack_state_game_over` / `blackjack_state_5` | 0x068078 / 0x0680D9 | GAME OVER / unused CONGRATULATIONS ending |
| `blackjack_new_shoe` / `blackjack_cards_left` / `blackjack_draw_card` | 0x065816 / 0x0658BC / 0x065A24 | ten-deck shoe |
| `mem_pool_init` / `_alloc` / `_free` | 0x0A5766 / 0x0A578A / 0x0A5873 | 100-entry pool at 0x171C for the card lists |
| `blackjack_queue_draw` / `blackjack_draw_queue` | 0x06AB04 / 0x06D1FC | 10-slot draw request queue at 0x16D6, drawn by type every frame |
| [0x1601] / [0x1604] | RAM | game state 0–5 / sub-state |
| 0x16B5 | RAM | player record: +0 bank (32-bit, ×10), +2/+4 bets of hands 1/2, +9 hand 1 cards |
| [0x169E] | RAM | dealer's cards |
| 0x163A | RAM | shoe: copies left of each of the 52 cards (bit masks) |

## Open questions

- Is insurance implemented anywhere? No routine for it was found.
- What was meant to lead to the "finished the game" ending (state 5)?
- (Answered: SPLIT and DOUBLE are implemented; a blackjack pays 3 to 2; under $1 the game shows
  GAME OVER and leaves; the deal depends on the frame counter, so it varies with timing *(code)*.)
