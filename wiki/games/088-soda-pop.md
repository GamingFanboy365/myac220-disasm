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
- The bartender pours a mug and slides it along his counter. A customer who catches it scores
  **+100**, drinks, and slides the empty mug back; catching the empty mug also showed **+100**.
  Floating **−100** and **−200** marks also appeared and took the score back down (cause not
  pinned down: a missed mug or a customer reaching the bar are the likely ones *(inferred)*).
- The clock is slow in the emulator: it went from 1:59 (frame 500) to 1:39 (frame 2 875), i.e.
  about 120 frames per displayed second (see Open questions).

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

- Frame wait argument 2 *(code)*. The clock's slow rate in the emulator (about half real time)
  may be connected with this, but was not checked.

## Open questions

- Is the clock really meant to run at about half speed? Repro: `myac220emu ROM -c 88 -f 3000 -e 125`
  and compare the clock at frames 500 and 2 875.
- What exactly costs −100 / −200, and what happens at time-up or at 5 000 points?
