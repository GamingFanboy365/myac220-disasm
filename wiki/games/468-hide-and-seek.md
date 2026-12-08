# Hide And Seek (HIDE AND SEEK)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 468 |
| Program ID | 0x73 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 18 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 468` |

A listening-and-looking quiz: a farm picture is split into two halves, an animal hides in one of
them and its call is played; the player picks the half where it hides *(observed)*. Flow and
feedback as in [Find The Largest Number](450-find-the-largest-number.md).

Program 0x73 also runs Memory Test (listed under Mini Game → PUZZLE), [Which One Is Redundant](469-which-one-is-redundant.md), [Find The Other Part](470-find-the-other-part.md), [Find The Figure](471-find-the-figure.md), [Tangram](472-tangram.md), [Divide Cookies Evenly](473-divide-cookies-evenly.md), [Find The Most Heavy](474-find-the-most-heavy.md), [Percussion](475-percussion.md) and [What Is The Most](476-what-is-the-most.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 468 of the bank's main switch, at 0x034C93, calls
**`hideandseek_main` (0x030000)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034C9C): the game logic runs every second frame. The twin case 568
at 0x034CA1 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A farm scene divided by a dotted white line: on the left a tree house, a dirt path and a wooden
  signpost; on the right hay bales and a white fence. A pink speaker button sits on the line. A red
  dashed frame covers the chosen half (yellow while being chosen).
- An animal peeks out from behind the signpost or the hay (a rabbit, a cow, a mouse ...), and an
  animal sound starts on SPU channel 1 when the question appears.
- One of five answers in the scripted run was right (a mouse behind the signpost, left half).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | choose the half *(observed)* |
| A | answer *(observed)* |
| Back | "paused" box *(observed)* |
| — | whether a button replays the sound through the speaker was not determined |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). A wrong
answer shows the cross and moves on to the next question; there is no second try *(code)*.

## Graphics

*(observed)* Bright cartoon farm with a big tree and mountains behind; small animal sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 23–45 sample starts per 250 idle frames, no drop-out.
Channel 1 played one sample per question (0x0A2D6B, 0x0A3A81, 0x0A509F, 0x0A8B01, ...; 0x0A2D6B
again for the fifth question): the animal calls *(inferred)*.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 7)* This game uses the quiz shell shared by the twenty question games of bank 7
(feedback banner and Achievement block identical in all; see [Find The Largest
Number](450-find-the-largest-number.md#code-map)).

| Routine or RAM | Address | Role |
|---|---|---|
| `hideandseek_main` | 0x030000 | per-frame handler |
| `hideandseek_play_unit` | 0x030142 | stages 1-3: draw_background on the first frame, input, question |
| `hideandseek_question` | 0x03015E | question state machine (switch on 0x1607): draws the scene (hideandseek_draw_scene), … |
| `hideandseek_draw_background` | 0x031AB9 | clears sprites and maps; TEXT1 = map 0 (palette set 0x17) and map 1 (palette set 0x20) |
| `hideandseek_draw_scene` | 0x031B1F | draws the hiding places and characters of the current question with … |
| `hideandseek_next_screen` | 0x0319F8 | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `hideandseek_feedback_update` | 0x038B7F | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `hideandseek_achievement_screen` | 0x0389C9 | stars per unit from the result bits; A closes it |
| `hideandseek_record_right_answer` | 0x038BF1 | result word of the unit, one bit per right answer |
| `hideandseek_finish_and_exit` | 0x038C47 | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1602] | RAM | unit 0–2 |
| [0x1603] | RAM | question 0–7 |
| [0x160B] / [0x160C] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- Can the sound be replayed? No key for it was found: the input routine reads the arrow keys, A
  and the exit key 0x0D only *(code, `hideandseek_input`)*.
