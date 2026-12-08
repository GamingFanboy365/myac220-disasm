# Percussion (PERCUSSION)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 475 |
| Program ID | 0x73 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 25 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 475` |

A free-play percussion set: five instruments on screen, each played by one button, over a
backing tune *(observed)*. There are no questions, ticks or crosses.

Program 0x73 also runs Memory Test (listed under Mini Game → PUZZLE), [Hide And Seek](468-hide-and-seek.md), [Which One Is Redundant](469-which-one-is-redundant.md), [Find The Other Part](470-find-the-other-part.md), [Find The Figure](471-find-the-figure.md), [Tangram](472-tangram.md), [Divide Cookies Evenly](473-divide-cookies-evenly.md), [Find The Most Heavy](474-find-the-most-heavy.md) and [What Is The Most](476-what-is-the-most.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 475 of the bank's main switch, at 0x034D2D, calls
**`percussion_main` (0x032C2A)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034D36): the game logic runs every second frame. The twin case 575
at 0x034D3B runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle run, the scripted-press run, and a run pressing Up, B and Right)*

- Title card "Percussion" with musical notes, then a green checkered field with five instruments:
  maracas at the left, a triangle at the top, a pair of cymbals in the middle, a tambourine at the
  right and a drum at the bottom. A row of five numbered buttons **1–5** runs along the top, one of
  them darker (selected).
- Each press makes the matching instrument shake or swing, draws a cyan ripple over it and starts
  its sample on SPU channel 0.
- B moves the selection along the numbered buttons (1 → 2). What the number changes (tune, tempo or
  pattern) was not determined.

## Controls

| Button | Instrument / action | Sample (channel 0) |
|--------|--------|--------|
| A | cymbals *(observed)* | 0x0B1C11 |
| Up | triangle *(observed)* | 0x0AFD01 |
| Right | tambourine *(observed)* | 0x0B09AB |
| Down | drum *(observed)* | 0x0B0EFF |
| Left | maracas *(observed)* | 0x0B1687 |
| B | next numbered button *(observed)* | — |
| Back | "paused" box *(observed)* | 0x047565 |

## Screens and modes

Title card → instrument screen *(observed)*. No end.

## Graphics

*(observed)* Green checked tablecloth pattern with darker round bushes along the bottom; shiny
cartoon instruments; pale blue number buttons.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* A backing tune: 55–76 sample starts per 250 frames after the
title card in a 2 000-frame idle run, no drop-out.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 7)*

| Routine | Address | Role |
|---|---|---|
| `percussion_main` | 0x032C2A | per-frame handler |
| `percussion_title_card` | 0x032DDB | stage 0 |
| `percussion_input` | 0x032D30 | B moves the number selection; arrows and A pick an instrument (flags 0x1604–0x1606); exit key 0x0D |
| `percussion_play` | 0x032E0E | stage 1 |
| `percussion_instruments` | 0x032E29 | animates and plays the picked instrument; the number buttons restart a song |

## Open questions

- Which song each of the buttons 1–5 starts. In code a number button stops the music and starts a
  song (`percussion_instruments`), so they select the backing track *(code; the songs were not
  identified)*.
- Does the game ever judge the player's timing? No scoring or timing check was found in the named
  routines *(code)*.
