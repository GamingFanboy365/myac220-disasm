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
(level 1: the numeral 5) *(observed: pieces and silhouette; no piece was placed in the runs)*.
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
  A and B pressed on tray pieces and on the silhouette did not move or select a piece visibly
  in two runs.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove *(observed)* |
| A, B | no visible effect in the runs *(observed)*; picking up a piece was not achieved |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. No piece placement, solution or level 2 was reached.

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

*(code, bank 2)* Only the handler `classictangram_main` (0x00E339) is named so far; the symbol file has no routine
or RAM notes for this game yet.

## Open questions

- How a piece is picked, turned and flipped; how RESTART is reached (a glove target, or B?);
  how many silhouettes there are.
