# Cake Party (CAKE PARTY)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 215 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → RELAX, entry 13 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 215` |

A row-matching puzzle with cakes: rows of cakes stand on a board, and a hand at the left edge adds
cakes to the end of a chosen row. Program 0x41 also runs [Super Porter](225-super-porter.md),
[Good Fisherman](218-good-fisherman.md), [Open Gold Box](221-open-gold-box.md),
[Gas Station](226-gas-station.md), [Cake Store](232-cake-store.md), the hidden
[Gold Miner](217-gold-miner.md) and other Mini Games.

Code entry points *(code, bank 4)*: case 215 of the program's main switch, at 0x08E344, calls
**`cakeparty_main` (0x06324E)**, then the frame wait with argument 2 (call at 0x08E34D).

## Gameplay

*(observed)*

- HUD: **LEVEL 1** and **SCORE 0000** at the top, **NEXT** with two cakes and **GOAL 0500** at the
  bottom, and an alarm clock over a tall blue bar at the right that empties as time passes.
- The board is a green checked table with eight rows. Cakes (cupcakes, cheese wedges, chocolate
  slices, pink cakes, cookies and others) are lined up from the right in rows of different
  lengths.
- A white glove on a striped rope at the left edge moves up and down between rows. A sent the
  two NEXT cakes into the current row from the left.
- In the scripted run the glove stayed on the top row and A was pressed often; that row grew until
  it reached the glove's line at the left, and the game ended at once (the screen went to the main
  menu at frame 698, with no game-over message seen at the 125-frame dump interval). A full row
  therefore seems to end the game *(inferred)*.
- No group of cakes was cleared: SCORE stayed 0000, so the matching rule was not seen.
- With no input the clock bar emptied slowly (about a third gone at frame 3 000) and nothing else
  happened.

*(code, bank 4, tenth pass)*

- Three equal cakes in a row or column vanish and score (`cakeparty_match_at` 0x06251C,
  `cakeparty_mark_matched` 0x0624B3). Up / Down move the mouse between six rows and A throws
  (`cakeparty_player_input` 0x062401); the next cake is rand(6) (`cakeparty_next_cake` 0x062234).
- *(Eleventh pass.)* A score gain of exactly 40, 50, 60, 70, 80 or 90 points in one frame adds a
  bonus of 40, 100, 180, 280, 400 or 550; a gain of more than 0x1D in a frame plays sfx 0
  (`cakeparty_draw_score` 0x061EC6) *(code; that this is a bonus for clearing 4–9 cakes at once,
  at 10 points a cake, is inferred)*.

## Controls

| Button | Action |
|--------|--------|
| Up / Down | move the glove between rows *(observed)* |
| A | push the NEXT cakes into the row *(observed)* |
| B, Left, Right | not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play → (row full) → main menu *(observed)*. Level clear and time-out were not reached.

## Graphics

*(observed)* A red brick wall with a scalloped red awning frames the green checked board; small
detailed cake sprites; blue and yellow HUD lettering.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 270–290 sample starts per 500 frames in the run with no
input, through all 3 000 frames.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 4; Gold Miner template)* `cakeparty_main` (0x06324E) is the per-frame handler;
`cakeparty_init` (0x061B05) runs on entry (music 0); `cakeparty_play_frame` (0x0630C4) is state 0
of [0x1601]; `cakeparty_update_timer` (0x063210) steps the time [0x1602] once every 30 game frames
and at 0 raises the time-up message (0x67); `cakeparty_update_message` (0x0630DB) shows the
level and result banners and then goes on (state 0, next level) or ends the game (state 1).

*(code, tenth pass)*

| Routine or RAM | Address | Role |
|---|---|---|
| `cakeparty_match_at` / `cakeparty_mark_matched` | 0x06251C / 0x0624B3 | three in a row or column / score |
| `cakeparty_player_input` / `cakeparty_next_cake` | 0x062401 / 0x062234 | six rows, A throws / next cake rand(6) |
| `cakeparty_draw_score` | 0x061EC6 | SCORE; bonus for a gain of 40–90 in one frame |

## Open questions

- Points per cake (10 is *inferred* from the bonus steps; the clearing rule is three equal cakes in
  a row or column *(code)*). When the time bar
  runs out the game raises the template's time-up message (`cakeparty_update_timer` 0x063210)
  *(code)*; as in Gold Miner, that probably ends the game *(inferred)*.
