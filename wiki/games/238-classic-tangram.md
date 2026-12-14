# Classic Tangram (CLASSIC TANGRAM)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 238 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Mini Game → PUZZLE, entry 22 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 238` |

A tangram puzzle: seven flat wooden pieces in a square tray are to be laid over a dark silhouette
(level 1: the numeral 5) *(observed: pieces and silhouette; no puzzle was finished in the runs)*.
The tangram is a dissection puzzle of seven pieces ("tans": five triangles, a square and a
parallelogram) that must all be used, without overlap, to form a given outline (checked with a
web search: [Wikipedia, "Tangram"](https://en.wikipedia.org/wiki/Tangram)). The Education
catalog has a separate Tangram (472, program 0x73), not examined here. Program 0x23 also runs
[Link Water Pipe](237-link-water-pipe.md), [Trampoline](253-trampoline.md),
[Fishing](254-fishing.md), [Spring Mice](235-spring-mice.md),
[Rope Skipping](236-rope-skipping.md), [Brain Age Test](239-brain-age-test.md),
[Flag Match](242-flag-match.md), Block Construction, Fruit Family and Wonderful Pompon.

Code entry points *(code, bank 2)*:

- `main` case 238 at 0x080316 calls **`classictangram_main` (0x00E339)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 1 (call at 0x08031F).
- The twin case 338 at 0x080324 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- Sweet-shop setting: a striped awning across the top, pink bricks, a pale-green checked play
  area with an ice-cream pattern, cherries in a corner.
- Left column: a **LEVEL 1** sign, a small striped picture of the target shape (a "5"), a
  **RESTART** label, and a wooden tray holding the seven pieces arranged as a square.
- The play area shows the target as a large dark-grey silhouette of the numeral 5.
- A white glove moves freely (in small steps, not cell by cell) over the tray and the play area.
  It starts at (0x38, 0xB2), over the tray *(code: `classictangram_reset_puzzle` 0x00E679;
  glove x/y at [0x161F]/[0x1620])*. The glove is drawn closed while A is held *(code:
  `classictangram_draw_hud` 0x00E4D4)*.
- Earlier runs saw no effect from A and B presses on tray pieces and on the silhouette. Those
  runs tapped A without moving; a tapped tray piece does not turn (see below), which explains it
  *(inferred)*.

### Rules

- **Pick up and drag.** Pressing A picks the topmost piece under the glove and brings it to the
  top of the drawing order; holding A while using the D-pad drags it with the glove *(code:
  `classictangram_input` 0x00F45E, `classictangram_pick_piece` 0x00E6DC; observed: with A held
  from frame 300 to 420 and Right/Up held from 320, the tray's square came out of the tray and
  stayed on the play area after release)*.
- **Dropping.** A piece released with the glove over the tray goes back to its start; elsewhere it
  is kept inside the play area *(code: `classictangram_drop_piece` 0x00F674)*.
- **Turning.** A tap of A (press and release without moving) on a piece that has already been
  dropped out of the tray turns it an eighth of a turn (45 degrees) after a 20-frame animation
  *(code: `classictangram_rotate_piece` 0x00EFEE, orientation (o+1)&7; observed: after the drag
  above, the square sat on the board as a diamond at frame 460, and a tap at frame 480 left it
  upright by frame 540)*. Turning is the only change: no code for flipping a piece was found.
- **RESTART.** Releasing A with the glove on the RESTART label puts every piece back in the tray
  *(code: 0x00F45E, `classictangram_reset_puzzle` 0x00E679)*.
- **Solving.** After each release the game checks every piece. A piece counts as placed when its
  orientation matches its target and it is within 4 pixels of it (squared distance under 16); it
  then snaps onto the target. The two pairs of equal pieces (3 and 4, 5 and 6) may swap targets.
  The puzzle is solved when all seven match *(code: `classictangram_check_solved` 0x00F0C6,
  `classictangram_target_distance` 0x00F3BF)*.
- **Puzzles.** There are 10 puzzles ([0x1601] 0–9). A solved puzzle blinks for 3 seconds, then
  the next one starts; after the tenth an ending blink plays and the game exits *(code:
  `classictangram_main` 0x00E339)*.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove *(observed)* |
| A | press: pick up the piece under the glove; hold with the D-pad: drag it; tap: turn a piece already out of the tray by 45 degrees; release on RESTART: restart the puzzle *(code 0x00F45E; drag and turn observed)* |
| B | nothing: `classictangram_input` reads only key codes 0–3 (D-pad) and 6 (A) *(code 0x00F45E)*; no visible effect in the runs *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. A piece was dragged out of the tray and turned *(observed)*;
no solution or level 2 was reached. Ten puzzles in all *(code, see Rules)*.

## Graphics

*(observed)* Pastel candy-shop graphics with a wood-grain tray; the pieces are drawn as one carved
square divided by grooves.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 73–86 sample starts per 300 frames, 20
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 1-frame wait *(code)*.

### Code map

*(code, bank 2)*

| Address | Name | Role |
|---|---|---|
| 0x00E339 | `classictangram_main` | handler: 10 puzzles, blink between them, exit after the tenth |
| 0x00E463 | `classictangram_init` | resources, clears the puzzle number, starts music 0x18 |
| 0x00E4D4 | `classictangram_draw_hud` | level sign, small target picture, silhouette, glove, RESTART |
| 0x00E55B | `classictangram_draw_pieces` | draws the seven pieces in drawing order (list at 0x1624) |
| 0x00E679 | `classictangram_reset_puzzle` | pieces back to the tray, orientation 0, glove to (0x38, 0xB2) |
| 0x00E6DC | `classictangram_pick_piece` | topmost piece under the glove, moved to the top |
| 0x00E745 | `classictangram_glove_on_piece` | per-piece, per-orientation hit boxes |
| 0x00EFEE | `classictangram_rotate_piece` | 20-frame turn, then orientation (o+1)&7 |
| 0x00F0C6 | `classictangram_check_solved` | orientation and 4-pixel position test per piece, snap, equal-piece swap |
| 0x00F3BF | `classictangram_target_distance` | squared distance from a piece to a target slot |
| 0x00F45E | `classictangram_input` | glove, pick, drag, release (RESTART, drop or turn) |
| 0x00F674 | `classictangram_drop_piece` | back to the tray, or kept inside the play area |

RAM: glove [0x161F]/[0x1620]; held piece [0x1602] (−1 none); puzzle [0x1601]; action [0x1623]
(1 dragged, 2 turn, 3 picked); drawing order 0x1624 (7 entries, last on top).

## Open questions

- A solved puzzle and the ending have not been seen in the emulator.
