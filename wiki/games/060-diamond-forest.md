# Diamond Forest (DIAMONDFOREST)

Markers used below: *(observed)* = seen in `myac220emu`; *(code)* = read from the code or RAM,
with addresses; *(inferred)* = a conclusion not checked directly.

## Overview

| | |
|---|---|
| Catalog number | 60 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | none: hidden. No list or carousel entry uses slot 60 (see [the menu's unused content](../menu/unused-content.md#five-hidden-games)) |
| Start it | `myac220emu ROM -c 60` |

A gem-matching action puzzle. Program 0x12 also runs listed games such as Big Shot Checker, Sea
Fight, Pocket Change, Robot War and West Cowboy ([docs/game-list.md](../../docs/game-list.md)).

## Gameplay

*(observed)* Rows of coloured gems hang from the top of a ten-column field. A small character
at the bottom moves left and right one column at a time. It can pull gems out of the column
above it and throw them back up.

- **Pull (A):** takes the lowest gem of the column, together with any gems of the same colour
  directly above it, into the character's hands.
- **Throw (B):** sends the held gems back up the current column.
- Three or more gems of one colour disappear and score points. In code these need not be in a
  vertical line: when a thrown gem settles, the gems of its colour **connected** to it through
  any of the four neighbours (up, down, left, right) are counted, and more than 2 burst, worth
  count × 10 points (`diamondforest_check_match` 0x0779CA, `diamondforest_count_connected`
  0x078196, which steps row − 1, column + 1, row + 1, column − 1 through
  `diamondforest_step_pos` 0x078130) *(code; a sideways group was not set up in the emulator)*.
  An earlier version of this article said "in a vertical line"; that was too narrow.
- *(code, ninth pass)* Colour 7 is a **special gem**: thrown, it bursts the gems around it, worth
  100 (`diamondforest_clear_special` 0x077C26). Colours 8 and 9 cannot be pulled; a pull of a
  different colour from the gems held is refused with sound 2 (`diamondforest_pull_gems`
  0x076A1E).
- New rows push the field down over time. When gems reach the bottom, "GAME OVER" blinks and
  the game returns to the main menu.

The mechanic is like Data East's arcade game Magical Drop (1995) *(inferred from play; the game
and its date were checked with a web search)*. Nothing in the ROM names that game.

In a scripted run of about 16 700 frames *(observed)*:

- level 2 started at about frame 12 180, with a score of about 810;
- the field was refilled when the level started;
- the run ended with "GAME OVER" and a return to the menu at frame 16 705 (`bank 1 -> 0` in the
  log).

No crash, freeze or graphics fault was seen. *(Ninth pass, code.)* The level ends when the score
reaches the level's target, from the 32-bit table at 0xB46F (pop-up code at 0x086E33); there are
**10 levels**, then an all-clear message, and game over or all clear exit to catalog + 100
(`diamondforest_message_update` 0x084D99). Each level also sets its own row interval and
early-row depth (tables 0xB483 / 0xB465, `diamondforest_setup_level` 0x075846). The score stops at
99 999.

Sometimes a button press is ignored, for example B pressed at frame 420, just after the start
*(observed)*. This is probably a busy state (an animation running) rather than a fault
*(inferred)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move one column (20 pixels) *(observed)* |
| A | pull gems *(observed)* |
| B | throw gems *(observed)* |
| Up / Down | unused. The game never reads their key states (0x2022/0x2023) *(code)* |
| Back key (port C bit 11) | pause box with resume / exit. Exit returns to the main menu (frame 658 in a test run) *(observed)* |

**Key handling in bank 1** *(code)*. The scan at 0x0C7CD8 reads port C (0x7870) and maps each
button through 0x0C7227 to a Windows-style key code:

| Key code | Button | State cell |
|----------|--------|------------|
| 0x26 | Up | 0x2022 |
| 0x28 | Down | 0x2023 |
| 0x25 | Left | 0x2024 |
| 0x27 | Right | 0x2025 |
| 0x41 | A | 0x2026 / 0x2028 |
| 0x42 | B | 0x2027 / 0x2029 |
| 0x08 | Back | 0x202E |

Each state cell holds 3 (just pressed), 2 (held), 1 (just released) or 0 (up). Diamond Forest
reads them through the getter at 0x0C7E13.

## Screens and modes

*(observed)* One play screen. A "LEVEL 01" plaque sits on the left stone pillar and a
"SCORE 00000" plaque on the right pillar. A new level starts with a full field. Other screens
are the pause box and the blinking "GAME OVER". No title screen or options were seen.

## Graphics

*(observed)*

- Faceted gems in magenta, red, green, blue and yellow. Yellow appears to be a special gem
  *(inferred from RAM: colour code 0)*.
- The background is a dark jungle with two grey stone pillars carrying the plaques, and leafy
  plants and flowers along the bottom.
- The player is a small purple creature. A dotted line shows the column it aims at.

## Sound

Sound plays through the whole run *(observed: the recorded audio is never silent)*, so there is
probably background music *(inferred)*. Not identified.

## Unused content

None found inside the game. Up and Down are mapped in bank 1's key table but this game never
reads them *(code)*. That is normal for a shared key routine, not unused content.

## Notes for ports

- Field in RAM *(code, found by watching RAM)*: cell (row, column) at 0x1712 + 60 × row + 6 × column,
  10 columns, 6 words per cell. In word 1, low byte 6 = cell in the field and 2 = gem being held.
  Word 2, low byte = colour (1 magenta, 2 red, 3 green, 5 blue, 0 the yellow special gem).
  The ninth naming pass reads the field from code differently: cell = 0x1711 + 0x3C × row + 6 ×
  column, with the colour in bits 8–11 of word +3 (0 empty, 1–9; 7 the special gem, 8 and 9 not
  pullable) *(code, 0x075948)*. The two readings were not reconciled.
- Player x position at 0x101D; column = (x + 4 − 69) / 20 *(code, observed)*.
- Emulator note: with the current `src/main_emu.c`, `myac220emu ROM -c 60 -f 5600` prints false
  `rwatch 0CB8A7 pc=0CB8B1 frame=5308` lines, and longer runs can stop. The cause is the
  trace-history index (`hist_pos`, a signed `int`) overflowing after about 2^31 instructions. It
  is not a game fault. The runs above used a private copy with that index made unsigned.

### Code map

*(code, bank 1)* `diamondforest_main` (0x0C8A36) is the per-frame handler; `diamondforest_init`
(0x0C87D4) runs on entry (calls the set-up routines 0x0B4A6A and 0x077FCD). The key scan is at
0x0C7CD8 (see Controls).

| Routine or RAM | Address | Role |
|---|---|---|
| `diamondforest_setup_level` | 0x075846 | row interval and early-row depth by level; clears the field |
| `diamondforest_pull_gems` / `diamondforest_throw_gems` | 0x076A1E / 0x076D15 | A pull (colours 8/9 refused) / B throw |
| `diamondforest_check_match` / `diamondforest_count_connected` | 0x0779CA / 0x078196 | more than 2 connected gems burst, count × 10 |
| `diamondforest_clear_special` | 0x077C26 | colour 7 bursts its neighbours, 100 |
| `diamondforest_message_update` | 0x084D99 | LEVEL nn, level clear, game over, all clear after 10 |
| [0x1602] / [0x1603]–[0x1604] | RAM | level 0–9 / score (max 99999) |

## Open questions

- The row intervals per level (table 0xB483). (Answered: a level ends at a score target; the
  special gem bursts its neighbours *(code)*.)
