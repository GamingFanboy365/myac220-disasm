# Soda Pop (SODA POP)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 88 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → VENTURE, entry 6 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 88` |

A bartender game: customers come in at the far end of four counters and the player slides drinks
to them. The set-up (a bartender, four bars, serving customers and collecting empty mugs) is the
one of the 1983 arcade game Tapper (checked with a web search:
[Wikipedia, "Tapper (video game)"](https://en.wikipedia.org/wiki/Tapper_(video_game))); no link
between the two was checked. Program 0x13 also runs [Follow Me](095-follow-me.md),
[On Fire](096-on-fire.md), [Color Bead Loops](087-color-bead-loops.md),
[Magnet Boy](099-magnet-boy.md) and other Mini Games.

Code entry points *(code, bank 1)*: case 88 of the program's main switch, at 0x0C3C9B, calls
**`sodapop_main` (0x08BA43)**, then the frame wait with argument 2 (call at 0x0C3CA4).

## Gameplay

*(observed)*

- "LEVEL 1". HUD: a clock at top left starting at **2:00**, a coin score at bottom left and
  **GOAL 5000** at bottom right.
- Four wooden counters run from the left of the screen to the bar at the right, where the
  bartender stands in front of shelves of mugs and bottles. Customers (girls in different
  outfits, a boy with green hair and sunglasses) appear at the left end and walk along the
  counters.
- The bartender pours a mug and slides it along his counter. A customer catches it, drinks, and
  slides the empty mug back; a **+100** shows up around then. Floating **−100** and **−200** marks
  also appeared and took the score back down.
- *(code, bank 1, ninth pass)* The **+100** is scored when a customer **finishes drinking** and
  sends the mug back (`sodapop_customers_timers` 0x08AF47), not when the full mug is caught, and
  the bartender's catch of the empty mug scores nothing. *(Observed: with A every 60 frames, a
  customer caught a mug at frame 740 (`sodapop_customer_catch_mug` 0x08B1FA) with no change of
  score; the score [0x160D] went to 0x64 = 100 at frame 931, with `sodapop_return_mug` (0x08AD12)
  running at frame 932.)* An earlier reading here said catching the empty mug also scored +100;
  that was wrong.
- *(code, ninth pass)* **Penalties** come from a customer who waits too long and leaves, a full
  mug that runs off the end of the counter, and an empty mug that reaches the bar when the
  bartender is not on that counter, which breaks (sfx 0x80) (`sodapop_mugs_move` 0x08B303). The
  amounts grow: each bad result raises the penalty step (100, 200 … 500), and every second good
  result raises the reward step the same way (`sodapop_update_runs` 0x08AD86,
  `sodapop_score_result` 0x08ADBB; the score does not go below 0).
- The clock is slow in the emulator: it went from 1:59 (frame 500) to 1:39 (frame 2 875), i.e.
  about 120 frames per displayed second. This is the game's own rate, not an emulator fault: the
  clock steps one second every 60 calls of `sodapop_update_clock` (0x089B96), which runs once per
  call of `sodapop_main`, and `main` case 88 (0x0C3C9B) calls `wait_frames` with argument 2, so
  one displayed second takes 120 frames, about two real seconds *(code, bank 1)*.

## Controls

| Button | Action |
|--------|--------|
| Up / Down | move the bartender between the four counters *(observed)* |
| A | pour and slide a mug down the current counter *(observed)* |
| Left / Right | the bartender stepped along the bar a little *(observed; purpose not determined)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 1 → play *(observed)*. The end of the clock, the goal being reached, and later levels were
not reached in 3 000 frames.

In code *(bank 1)*: at 0:00 a time-up banner shows, then GAME OVER, and the game returns to the
menu; a level-clear banner leads to the next level, and after **level 8** an all-clear banner
shows before the menu (`sodapop_banner_level_clear_wait` 0x089DD5). The test that raises the
level clear (presumably the GOAL score *(inferred)*) was not traced.

## Graphics

*(observed)* A dimly lit saloon drawn in perspective: four long pale-wood counters fanning out
from the bar at right, a checked floor, mugs and bottles on the bar. Seven-segment style clock
digits in a dark box.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 160–210 sample starts per 500 frames during play. With
the emulator build that fixes the song-loop timing, a 2 700-frame run with no input started 94–135
samples per 300 frames from start to end, with no gap *(observed)*. Earlier builds stopped all
sound partway through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*. The clock's slow rate (about half real time) follows from it:
  60 game calls per displayed second *(code)*. A port should keep it.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `sodapop_main` / `sodapop_init` | 0x08BA43 / 0x08B9D5 | per-frame handler (called every 2 frames) / set-up on entry |
| `sodapop_play_reset` / `sodapop_play_show` | 0x08B572 / 0x08B7C4 | state 0: play variables, scene, HUD |
| `sodapop_read_input` | 0x08B972 | state 1: A, Up/Down, Left/Right |
| `sodapop_update_clock` | 0x089B96 | M:SS clock, 60 calls per displayed second; 0:00 → time up |
| `sodapop_banner_update` | 0x089F48 | banner states 0–9 (table 0xCB09) |
| `sodapop_banner_level_clear_wait` | 0x089DD5 | next level, or all clear after level 8 |
| `sodapop_banner_time_up` / `sodapop_banner_game_over_exit` | 0x089E02 / 0x089E6E | time up → GAME OVER → menu |
| [0x1600] / [0x1601] | RAM | main state (0 set-up, 1 play, 2 banner) / banner state |
| [0x1609] | RAM | level, 0-based (8 levels) |
| [0x1621] / [0x1622] / [0x1623] | RAM | clock minutes / seconds / call counter |
| `sodapop_customers_timers` / `sodapop_return_mug` | 0x08AF47 / 0x08AD12 | customer leaves (bad) or finishes drinking (good, mug back) |
| `sodapop_customer_catch_mug` / `sodapop_mugs_move` | 0x08B1FA / 0x08B303 | a customer catches a full mug / mugs: lost, caught or broken |
| `sodapop_update_runs` / `sodapop_score_result` | 0x08AD86 / 0x08ADBB | reward and penalty steps / ± 100 × (step + 1) |
| [0x160D]–[0x160E] / [0x160F]–[0x1610] | RAM | score / goal (32-bit) |

## Open questions

- Is the level cleared as soon as the GOAL is reached? (The
  clock rate and the time-up result are settled above *(code)*.)
