# Jumping Ball

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 288 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | Mini Game → ACTION, entry 24 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 288` |

A stacking-and-climbing game: a red ball with a face stands at the bottom of a jungle gorge while
grey stone blocks fall from the sky and pile up *(observed)*.

Program 0x32 is shared with 7 other games: [Ice Hockey](029-ice-hockey.md), [Curling](030-curling.md), [Mad Ball](289-mad-ball.md), [Glide Object](291-glide-object.md), [City Battle](292-city-battle.md), Tower Defense, [Submarine](294-submarine.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 288 at 0x0B3CE9 calls **`jumpingball_main` (0x084BF9)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 388 at 0x0B3CF7 runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "START!". HUD: **Height 0 m** at the top right, and at the left a vertical pole with red balls
  on it.
- Grey blocks with faces drop at random columns and stack on the ground between two rock pillars
  covered in vines. The blocks form a growing pile that the ball can presumably climb
  *(inferred from the Height counter)*.
- In the generic run the ball was crushed or trapped three times (game over at about frames 450,
  1050 and 2450); Height stayed at 0 m.
- **GAME OVER** screen: a yellow board titled **RANKING** with columns NO., NAME, SCORE and
  Height, filled with five preset **CPU** entries (750 / 1000 m, 600 / 750 m, 450 / 500 m,
  300 / 250 m, 150 / 0 m). The rows slide in one by one. Buttons: **A RESTART**, **B EXIT**.
  A started a new round *(observed)*.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) says the hero has to climb to the place where a devil left his girlfriend, while dodging
falling stones, with some objects to help.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the ball *(observed)* |
| A | jump *(inferred; the ball rose during A presses)*; on the ranking screen, restart *(observed)* |
| B | on the ranking screen, exit *(shown on screen; not pressed there)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

START! → play → GAME OVER / RANKING → RESTART or EXIT *(observed)*.

## Graphics

*(observed)* A bright sky with clouds framed by two brown rock columns, jungle plants at the
bottom, grey face-blocks; the ranking board is a yellow panel with an orange border.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 288 -f 2700`)* 90–123 sample starts per 300 frames over
the whole run (96, 117, 100, 119, 123, 115, 90, 104, 116), including the GAME OVER ranking screen
at the end. An earlier emulator build lost the music when a song looped, at about frame 1800
here; that is fixed ([docs/spu.md](../../docs/spu.md) §7).

## Unused content

None found. The ranking table only showed the preset CPU names; a name-entry screen was not
reached.

## Notes for ports

- Logic every second frame (wait argument 2).
- The preset ranking holds five CPU rows (see above); whether a player result is entered and
  saved was not seen.

## Open questions

- Is there a name entry for a new record? Does the table survive a power cycle?
- What does the pole at the left show?
