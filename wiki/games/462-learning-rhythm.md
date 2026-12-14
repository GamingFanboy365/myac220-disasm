# Learning Rhythm (LEARNING RHYTHM)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 462 |
| Program ID | 0x72 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 13 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 462` |

A whack-a-mole rhythm game: moles pop out of four holes one at a time, each pop sounding one note
of a tune, and the player swings a hammer at them *(observed)*. It is not a card viewer like
[Learning Fruits](481-learning-fruits.md) despite the name.

Program 0x72 also runs [Colors](458-colors.md), [Find The Differences](459-find-the-differences.md), [Learning Time](463-learning-time.md), [Matching](464-matching.md), [Find The Word](465-find-the-word.md) and [Find The Law](466-find-the-law.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 462 of the bank's main switch, at 0x034C0F, calls
**`learningrhythm_main` (0x0342FA)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034C18): the game logic runs every second frame. The twin case 562
at 0x034C1D runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed: idle run `-c 462 -f 1200`, the scripted-press run, and a run pressing A every 46
frames from frame 400)*

- Title card "Rhythm Learning" (with drums), then a meadow with four mole holes, a big wooden mallet
  at the right and a two-digit counter **00** at the top.
- Moles pop up from the holes one after another, near and far. Each pop starts one note sample on
  SPU channel 0, and the notes form phrases: one three-note phrase (0x0847BB, 0x085237, 0x085CB7)
  came at frames 181–273, 625–697 and 1 181–1 271 in the idle run, with other three-note phrases
  in between. There is no separate background music: the 2–4 sample starts per 250 idle frames are these
  notes.
- A swings the mallet (sample 0x08DBA5). When a swing hit a mole (frames 550, 1 050, 1 280) the
  mole showed dizzy yellow sparks, the counter changed from 00 to **01**, and the note for that mole
  was replaced by a different sample. The counter went back to 00 afterwards each time; it never
  passed 01.
- How the mallet is aimed was not determined: only A was pressed in these runs, and three of 24
  swings hit.

## Controls

| Button | Action |
|--------|--------|
| A | swing the mallet *(observed)* |
| D-pad | no visible effect seen from Right, Down and Left in the scripted run *(observed)*; the input routine reads only A and the exit key 0x0D *(code, `learningrhythm_input` 0x034450)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → mole field *(observed)*. No end, score screen or "Achievement" screen was seen.

*(code, bank 7)* A round is **24 moles**. Then the result screen (state 2,
`learningrhythm_result_screen` 0x0347CD) plays a voice: one of 3 (table 0x90FA) when 11 or fewer
moles were hit ([0x160B]), otherwise one of 2 (table 0x90FD). What the voices say was not checked.

## Graphics

*(observed)* Green meadow with pine trees, blue sky and clouds, a wooden fence at the back; brown
moles with big teeth; an orange-and-yellow mallet; orange digits with a white outline.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* See above: the moles play the tune; no drop-out in 1 500
frames.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 7)*

| Routine | Address | Role |
|---|---|---|
| `learningrhythm_main` | 0x0342FA | per-frame handler |
| `learningrhythm_init` | 0x034341 | first frame; no music (the mole notes are the only sound) |
| `learningrhythm_title_card` | 0x03438B | stage 0 |
| `learningrhythm_input` | 0x034450 | A, exit key 0x0D |
| `learningrhythm_play` | 0x034492 | stage 1 |
| `learningrhythm_mole_game` | 0x0344AA | moles from holes picked with rand(4), each with a note; mallet on A (sound 0x6E) |
| `learningrhythm_result_screen` | 0x0347CD | state 2: voice by the hit count [0x160B] after 24 moles |

## Open questions

- What does the counter count, and why does it go back to 00?
- Does the mallet always strike the mole that is up? The D-pad is not read by the input routine
  *(code)*, so it does not steer the mallet *(inferred: the mole routine itself was not traced for
  key reads)*.
