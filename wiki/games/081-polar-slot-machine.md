# Polar Slot Machine (POLAR SLOT MACHINE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 81 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → VENTURE, entry 5 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 81` |

A three-reel slot machine with a polar (ice and penguin) theme. Program 0x12 also runs
[Cups Changing](058-cups-changing.md), [30 Degree](057-30-degree.md), [PaoPao](059-paopao.md),
the hidden [Diamond Forest](060-diamond-forest.md) and other Mini Games.

Code entry points *(code, bank 1)*: case 81 of the program's main switch, at 0x0C3BFB, calls
**`polarslotmachine_main` (0x0CB741)**, then the frame wait with argument 1 (call at 0x0C3C04).

## Gameplay

*(observed)*

- The machine starts with **$500** (green counter at bottom right) and three readouts:
  **wins**, **coins** (the current bet) and **credits**.
- Three reels show three symbols each. Three numbered pay lines cross them (line 1 through the
  middle row, 2 through the top, 3 through the bottom).
- Buttons along the bottom: **BET ONE**, **BET TWO**, **BET MAX** and a round **SPIN** button.
  A highlight moves between the four. A on a bet button sets the bet (coins 1/2/3; the credits readout
  drops at once: 500 → 498 for BET TWO, but see below). A on SPIN with a bet set spins the reels, which stop one
  after the other about ten seconds later. A on SPIN with no bet did nothing.
- To the right, a pay table lists symbol combinations (penguins, fish, money bags and others, each
  "×3") with three columns of payouts, one per coin count; the top row pays 1000/2000 and a "$$$"
  jackpot.
- No winning spin was seen in the few spins tried, so payouts were not confirmed.
- When the bet is really paid: a later run pressed BET MAX (coins 3, credits shown 497), then BET
  ONE (credits shown 499), then SPIN. The credit account at 0x1634 stayed at 1000 through the bet
  presses and went to 998 only at SPIN (frame 501, `polarslotmachine_credits_debit`); the reels
  stopped and the state went to 20 (evaluate) at frame 822 *(observed with `MYAC_WATCH`)*. So the
  credits readout shows the credits minus the pending bet, while the code takes the bet at SPIN.

### Rules

*(code, bank 1)*

- **Credits.** The account starts at 1000 half-dollar units, shown as **$500**
  (`polarslotmachine_account_init` 0x0C9A25); a coin is 2 units (`polarslotmachine_credits_debit`
  0x0C9B38). A bet button is accepted only when the credits allow it, and SPIN only with a bet
  above 0 (`polarslotmachine_bet_state` 0x0BDA2B). With no credits left no bet is accepted, so
  the machine cannot spin *(inferred)*.
- **Lines.** A 1-coin bet pays only the middle line; 2 coins add a second row and 3 coins the third
  (code lines 1, then 2, then 0, `polarslotmachine_evaluate_lines` 0x0BE1BF). Which of the screen's
  line numbers 2 and 3 is code line 2 was not matched.
- **Payouts** per line (`polarslotmachine_line_payout` 0x0BDE78): three of symbol 5 pay 1000 /
  2000 / 5000 for 1 / 2 / 3 coins (the top row of the pay table, with "$$$" for 3 coins); three 4s
  pay 100, three 0s 50, three 2s 25, three 1s or three 3s 10; some mixed lines pay 5 or 2.
  Symbol numbers index the reel strips (tables 0xC286, 0xC297, 0xC2A8, 16 symbols each); which
  picture each number is was not matched.
- After a win a strip of ten sprites is drawn whose sprite set changes every 8 ticks
  (`polarslotmachine_draw_result_strip` 0x0AEA3D, seventh pass; that it is the blinking win strip
  is *(inferred)*).
- A win above 24 plays sfx 0x67, a smaller one 0x66; the win is counted up into the credits with
  sfx 0x68. Each reel stops at a random time, the second and third 10 and 20 steps after the first
  (`polarslotmachine_spin_start` 0x0BDABA). During the result display A skips to the end
  (`polarslotmachine_input_result` 0x0CB409).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the highlight over BET ONE / BET TWO / BET MAX / SPIN, wrapping round *(observed)* |
| A | press the highlighted button *(observed)* |
| B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

One machine screen *(observed)*. No title or game-over screen was seen.

## Graphics

*(observed)* The machine is set in a wall of ice blocks, with a frosty "Polar Slot Machine" logo
top left, white reels with cartoon penguins, fish and other symbols, coloured pay lines with
numbered markers at each end, and the orange/red/purple pay table at right.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 115–150 sample starts per 500 frames in the scripted
run. With the emulator build that fixes the song-loop timing, a 2 700-frame run with no input
started 72–111 samples per 300 frames from start to end, with no gap *(observed)*. Earlier builds
stopped all sound partway through this game (an emulator bug, since fixed).

## Unused content

- **Case 0 of the bet switch** (table 0xC331) calls `polarslotmachine_unused_timer_check`
  (0x0BE31C), but a `> 0` test on the pressed button [0x1619] just before the switch skips it, so
  it can never run *(code)*. Nothing else calls it (seventh pass). On its first call it sets
  [0x162C] = 0 and [0x162D] = (credits / 10 + 14) × 8, at most 0x640; later calls return 1 while
  [0x162C] ≤ 0x40 and keep [0x162C] within 0x40 of [0x162D] *(code)*. [0x162C]/[0x162D] are also
  the words of an effect with sfx 0x69 in `polarslotmachine_count_up_tick` (0x0AF144). What the
  check was for is not known; its name is a guess.
- **A ×5 bet.** `polarslotmachine_spin_start` multiplies the debit by 5 when [0x161C] is set, and
  no slot routine writes [0x161C] *(code)*; it stayed 0 in a run with a spin *(observed)*.
  Possibly a leftover option *(inferred)*.
- Also listed in [the games' unused content](../unused-content-games.md).

## Notes for ports

- Frame wait argument 1 *(code)*.
- The readout drops when a bet button is pressed, but the account is only debited at SPIN
  *(observed)*; an earlier version of this note said the bet was taken at once.

### Code map

*(code, bank 1)* `polarslotmachine_main` (0x0CB741) is the per-frame handler;
`polarslotmachine_init` (0x0CB6AF) runs on entry (rand, `polarslotmachine_account_init`
0x0C9A25).

| Routine or RAM | Address | Role |
|---|---|---|
| `polarslotmachine_handle_input` | 0x0CB441 | input by state: buttons, spin, result |
| `polarslotmachine_input_buttons` | 0x0CB32B | Left/Right highlight, A press |
| `polarslotmachine_new_round` / `polarslotmachine_bet_state` | 0x0BD9EF / 0x0BDA2B | states 0 and 1 |
| `polarslotmachine_spin_start` / `polarslotmachine_reels_spin` | 0x0BDABA / 0x0BDB31 | states 10 and 11 |
| `polarslotmachine_evaluate_lines` / `polarslotmachine_line_payout` | 0x0BE1BF / 0x0BDE78 | state 20 |
| `polarslotmachine_result_display` / `polarslotmachine_credit_win` | 0x0BE289 / 0x0BE244 | state 21, count-up |
| `polarslotmachine_credits_get` / `_debit` / `_add` | 0x0C9A69 / 0x0C9B38 / 0x0C9BF0 | the account |
| `polarslotmachine_draw_reels` / `polarslotmachine_draw_counters` | 0x0AE2D8 / 0x0AE43A | drawing |
| `polarslotmachine_draw_result_strip` | 0x0AEA3D | ten-sprite strip after a win, changing every 8 ticks |
| `polarslotmachine_unused_timer_check` | 0x0BE31C | credits-based timer check, reached only from the dead bet case 0 |
| [0x1600] | RAM | state: 0 new round, 1 bet, 10 spin start, 11 spinning, 20 evaluate, 21 result |
| [0x1615] / [0x1619] | RAM | highlight 0–3 / pressed button (1–3 bet, 4 SPIN) |
| [0x161A] / [0x161B] | RAM | bet / total win |
| 0x1634 | RAM | credit account (32 bits, half-dollar units) |
| [0x1602]–[0x1604] | RAM | reel positions |
| [0x162A] | RAM | layout selector read by every draw routine; written only outside the slot code (open) |

## Open questions

- Which pictures the symbol numbers 0–5 are; which screen line is code line 2.
- What [0x162A] selects and what writes it.
- What happens on screen when the credits run out (the code then refuses every bet).
- (Answered from the code: the payouts above; lines 2 and 3 count only with 2 or 3 coins.)
