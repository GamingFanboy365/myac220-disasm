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
  A highlight moves between the four. A on a bet button sets the bet (coins 1/2/3, taken off the
  credits at once: 500 → 498 for BET TWO). A on SPIN with a bet set spins the reels, which stop one
  after the other about ten seconds later. A on SPIN with no bet did nothing.
- To the right, a pay table lists symbol combinations (penguins, fish, money bags and others, each
  "×3") with three columns of payouts, one per coin count; the top row pays 1000/2000 and a "$$$"
  jackpot.
- No winning spin was seen in the few spins tried, so payouts were not confirmed.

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

None found.

## Notes for ports

- Frame wait argument 1 *(code)*.
- The bet is taken from the credits when a bet button is pressed, not when SPIN is pressed
  *(observed)*.

### Code map

*(code, bank 1)* `polarslotmachine_main` (0x0CB741) is the per-frame handler;
`polarslotmachine_init` (0x0CB6AF) runs on entry (rand, set-up routine 0x0C9A25). No game
routines have been named yet.

## Open questions

- Payouts for each line and coin count; whether lines 2 and 3 count only with 2 or 3 coins
  *(not checked)*.
- What happens when the credits run out?
