# Wonderful Pompon (WONDERFUL POMPON)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 244 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 22 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 244` |

An action game with fluffy balls: the player's yellow ball rolls over a swirling background, and other
coloured balls drift in; balls of the background's colour are destroyed by bumping into them, others
with bombs *(observed play; the colour rule is from the Denver list)*.

Program 0x23 is shared with 10 other games: [Spring Mice](235-spring-mice.md), [Rope Skipping](236-rope-skipping.md), [Link Water Pipe](237-link-water-pipe.md), [Classic Tangram](238-classic-tangram.md), [Brain Age Test](239-brain-age-test.md), [Block Construction](240-block-construction.md), [Fruit Family](241-fruit-family.md), [Flag Match](242-flag-match.md), [Trampoline](253-trampoline.md), [Fishing](254-fishing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 244 at 0x08039A calls **`wonderfulpompon_main` (0x07DF47)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 344 at 0x0803A8 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "GET READY". HUD: **LEVEL 01** (top left), a counter **000/030** (top right), three hearts (bottom left),
  a clock icon (bottom right).
- Small balls with eyes (brown, blue, purple, green, yellow, red) come in from the edges. The right number
  of the counter fell as they came in (030 → 029 → … → 018), and the left number rose to 001 and 002;
  so 30 balls make the level and the left number counts balls destroyed *(inferred)*.
- A set off a ring-shaped burst around the yellow ball (a bomb). During the run the background colour
  changed from teal to green, and one heart was lost (3 → 2, about frame 1 300).
- With no input: "GAME OVER" at about frame 1 800, then the main menu (frame 1 900).
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A for a bomb; the yellow ball destroys balls of the background
  colour by touching them and other colours with bombs; random items appear.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the ball *(observed for Right)* |
| A | bomb *(observed)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

GET READY → play → GAME OVER → main menu *(observed)*. In code the state [0x1601] is 0 level set-up,
1 GET READY, 2 play, 3 game over (sound 0x5E, message, then the menu) and 4 level clear (sound 12,
message, next level). The level [0x1603] starts at 1; clearing level 7 shows a different, final
message (sprite 0x75): there are **7 levels** *(code, bank 2, `wonderfulpompon_level_clear`
0x07E306; that the game then ends was not traced)*.

## Graphics

*(observed)* A full-screen spiral pattern in teal (later green); round fluffy ball sprites with eyes.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 244 -f 2400`, no input)* Sample starts per 300 frames: 61, 53, 79, 85, 79, 89, 68, 97;
30 distinct waves; most started: 0x13D3D7, 0x150DD1, 0x132CE5. The last counts (from about frame 1 900) are the main menu. No drop-out.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.
- The player starts at (0xA0, 0x78), the centre of the screen; unused ball slots hold −0x32 *(code,
  `wonderfulpompon_level_reset` 0x07E413)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `wonderfulpompon_main` | 0x07DF47 | per-frame handler |
| `wonderfulpompon_level_setup` / `wonderfulpompon_level_reset` | 0x07E012 / 0x07E413 | state 0 |
| `wonderfulpompon_get_ready` | 0x07E0A4 | state 1 |
| `wonderfulpompon_play` | 0x07E0C4 | state 2: player, balls, bombs, items, HUD |
| `wonderfulpompon_msg_game_over_then_exit` | 0x07E274 | state 3 |
| `wonderfulpompon_level_clear` | 0x07E306 | state 4 |
| [0x1601] | RAM | state 0–4 |
| [0x1603] | RAM | level, from 1 (7 levels) |
| [0x160B] | RAM | play paused flag (play routines skipped while set) *(inferred)* |
| [0x160C]/[0x160D] | RAM | player x/y |
| 0x170B–0x1734 | RAM | ball tables |

## Open questions

- What the clock icon does; what costs a heart.
