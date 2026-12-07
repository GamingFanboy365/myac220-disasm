# Bomb Chain Unlimited (BOMB CHAIN UNLIMITED)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 277 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → PUZZLE, entry 24 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 277` |

A bomb-placing puzzle: the player has a few red bombs in a tray and a board with green bombs near
its corners; the name suggests that bombs are placed so that one blast sets off the others in a
chain *(inferred; no bomb was placed or set off in the runs)*. Program 0x31 also runs
[Silversphere](272-silversphere.md), [Seven](280-seven.md), [Move Squares](281-move-squares.md),
[Puzzle Ball](287-puzzle-ball.md), [Hell Marksman](269-hell-marksman.md),
[Anti Gravity Robo](274-anti-gravity-robo.md), [IQ Cow](271-iq-cow.md),
[Water Rescue](273-water-rescue.md) and other Mini Games.

Code entry points *(code, bank 3)*:

- `main` case 277 at 0x0B3BF7 calls **`bombchainunlimited_main` (0x0A0000)**, then the battery
  icon routine, sets 0x1FEE and calls `wait_frames` with argument 1 (call at 0x0B3C00).
- The twin case 377 at 0x0B3C05 reads the return catalog from [0x2161] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- Top left: a cartoon man with yellow hair and a pink top, holding a lit black bomb and covering
  his mouth, above **level 01**.
- Below him a narrow tray (2 columns × 5 rows) holding three round red/purple bombs marked "1".
- The board is a 10 × 10 grey-and-white checkerboard in a dark frame with a notch in the middle of
  each side. Level 1 has four green bombs marked "1", one near each corner.
- A white glove starts in the tray. A on a red bomb made the glove carry it; Left/Right/Up/Down
  then moved the glove and bomb within the tray, and the bombs were shuffled around the tray.
  The glove did not leave the tray in the runs, so no bomb reached the board.
- In the generic run two tray bombs marked "1" became one bomb marked "2" (around frame 1 100–
  1 200), so bombs may combine *(observed once; cause not isolated)*.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove (within the tray in the runs) *(observed)* |
| A | pick up / put down a tray bomb *(observed)* |
| B | not determined |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. No detonation, level clear or failure was seen.

## Graphics

*(observed)* Flat slate-blue interface, a glossy cartoon character, small shiny bomb sprites with
coloured fuses and numbers.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 74–99 sample starts per 300 frames, 17
distinct waves; none while the pause box was up.

## Unused content

None found; not searched.

## Notes for ports

- 1-frame wait *(code)*.

## Open questions

- How bombs are carried to the board; what the numbers mean (blast range?); how a chain is
  started; what "Unlimited" refers to.
