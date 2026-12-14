# Test mode (TEST MODE)

Markers used below: *(observed)* = seen in `myac220emu`; *(code)* = read from the code or ROM,
with addresses; *(inferred)* = a conclusion not checked directly.

## Overview

| | |
|---|---|
| Catalog number | 2 |
| Program ID | 0x01 |
| Flash bank | 0 (the menu bank) |
| How to reach it | hold Up + Left, A + B, A + Back, or both volume keys while the unit starts *(code 0x0A14F9–0x0A1563; all four observed in the emulator)*. Up + Left and A + B open the item list; A + Back opens the Button Test and both volume keys the Memory Test directly (see [Screens and modes](#screens-and-modes)) |
| Start it | `myac220emu ROM -c 2` |
| Version line | "Date:2018-03-20 Version:1905" |

A factory test menu built into the menu program. How the start-up code checks the keys is
described in [docs/menu.md](../../docs/menu.md#test-mode-hidden). It has not been tried on a real
unit.

## Gameplay

Not a game. The main screen, "TEST MODE / Select the item:", lists five items *(observed)*:

1. Memory Test
2. Button Test
3. Video Test
4. Sound Test
5. Exit

### 1. Memory Test

*(observed)* The screen is headed "MEMORY TEST". It first shows "RAM Test:" with a green PASS.
"ROM Checksum:" then shows "Waiting..." while the test reads the flash one bank at a time, banks 0
to 7. The log shows the bank switching back and forth from about frame 242 to 380, roughly 17
frames per bank. At the end eight lines appear, one per bank: a four-digit hex sum and a green
PASS. For this dump the sums are 97C4, E97A, 826D, 7F46, 6C4D, F978, B023 and CB41.

- "A check all" runs the checksum again; "B exit" returns to the test menu *(observed)*.
- `test_mode_memory_test` (0x076CE2) calls `test_mode_run_checksum` (0x00ED92) for each bank. It
  turns IRQ and FIQ off, copies the summing code at 0x00ECE1 to RAM 0x0400 and jumps there. That
  code selects the bank, adds up every word of the segments (toggling port B bit 6 once per
  segment), stores the sum in 0x0604 and the word at the last segment's 0xFFFE in 0x0605, selects
  the menu program again and returns to 0x00EDB5. The four hex digits are drawn by
  `test_mode_draw_hex` (0x076AD7) *(code; see [docs/memory-map.md](../../docs/memory-map.md))*.
  With `MYAC_BREAK_PC=ED92` and A on the Memory Test item, the run stops in this routine, called
  from 0x076DFA, at frame 143, and the screen at frame 450 is the checksum page above. A break on
  0x00EE4F does not stop in that run *(observed)*. Earlier versions of this article said the
  Memory Test used the code at 0x00EDC1, copied by 0x00EE4F: that pair belongs to the Button
  Test (below). The PASS/FAIL comparison was not traced. That the word at 0xFFFE is the expected
  sum is *(inferred)* from where it is stored.
- While another bank is selected the screen shows garbled tiles. The font and backgrounds come
  from bank-0 flash, and the bank-select lines change the flash address for every bus master *(the
  garbling is observed; that real hardware does the same is inferred)*.

### 2. Button Test

*(observed)* Choosing this item opens a screen headed "ROM Test: PASS" (PASS in green). It shows:

- a D-pad of four arrow icons;
- two round buttons, A on the left and B on the right;
- a row of four small icons;
- four colour bars (magenta, red, green, blue);
- "Press the B button to exit".

A button's icon turns yellow while the button is held:

| Input | Icon lit |
|-------|----------|
| Up, Down, Left, Right | matching D-pad arrow |
| A / B | left / right round button |
| port C bit 1 (0x0002) | 2nd small icon (a volume key, *inferred*) |
| port C bit 0 (0x0001) | 3rd small icon (the other volume key, *inferred*) |
| port C bit 11 (0x0800, Back) | 4th small icon |
| port C bits 2, 3, 4, 12, 13, 14, 15 | nothing |

The first small icon was never lit by any port C bit tried.

The heading's check is a single read. `test_mode_button_test_update` (0x077A6A) calls
`test_mode_run_read_bank_word` (0x00EE4F) from 0x077B1C. That routine sets up the same way as the
Memory Test but copies the code at 0x00EDC1 to RAM: it selects the bank, puts the word at
segment [0x0607]:0xFFF9 in 0x0604 and the bank number in 0x0605, selects the menu program again
and returns to 0x00EE72 *(code)*. With `MYAC_BREAK_PC=EE4F` and Down, A from the item list, the
run stops there at frame 122; the screen is the "ROM Test: PASS" page *(observed)*. The keys and
their icons come from the 7-word entries of the table at 0x00F1DA, counted by
`test_mode_count_buttons` (0x076FEE) *(code)*.

A short press of B does not exit, even though the screen says "Press the B button to exit". B held
for 90 frames was still on the screen; held for 150 frames it had returned to the test menu. This
matches "Press and hold the B button for 2 second to exit" in the unused text below.

### 3. Video Test

*(observed)*

- The first picture is split in two. The top half is a grey scale in eight steps from black to
  white. The bottom half has eight bars: white, yellow, cyan, magenta, red, green, blue, black.
  It stays until A is pressed.
- Each press of A then shows a full screen of red, green, blue, black and white, in that order.
  The next A returns to the test menu.
- Right and Down do nothing.

### 4. Sound Test

*(observed)* The screen is headed "SOUND TEST", with a key legend: Next RIGHT, Previous LEFT,
Repeat A, Exit B. Below it is "Sound Number: 000".

- Right and Left step through numbers 000–009, wrapping in both directions: Left from 000 gives
  009, and any multiple of 10 presses of Right comes back to the same number.
- Each number plays when chosen, and A plays it again. Number 000 plays for several seconds;
  001–003 are short.
- A short tap of B exits at once.
- The ten sounds were not identified.

### 5. Exit

*(observed and code)* This item does not go back to the main menu. It runs the power-off stub,
the same one the menu uses for idle shutdown:

- the log shows port D writes from RAM 0x0404–0x0421 (the stub copied from 0x0A738C);
- the CPU then ends in the endless loop at 0x0A73F8, after writing 0xA00A to 0x780E (0x0A73E6),
  which powers the system down *(code; see [docs/hardware.md](../../docs/hardware.md))*.

On a real unit this should switch the unit off *(inferred)*. The emulator does not model power-off,
so it keeps showing the last picture, with the lower half garbled. The `game=` value in that log
line (D407) is meaningless: the stub has overwritten the cell it is read from.

## Controls

*(observed)*

| Screen | Up / Down | A | B | Left / Right |
|--------|-----------|---|---|--------------|
| Test menu | move the highlight | choose | no effect | not checked |
| Memory Test | — | check again | back | — |
| Button Test | lights an arrow | lights a button | lights; hold about 2 s to leave | light arrows |
| Video Test | no effect | next picture | not checked | no effect |
| Sound Test | no effect | repeat | back | previous / next sound |

## Screens and modes

The test mode's state [0x1601] is 0 at entry, 1 for the item list, 2 to leave and 10–14
(0x0A–0x0E) for the five items *(code)*. The entry state, `test_mode_state_entry` (0x076811), picks
the first screen from the keys still held:

| Held at the entry state | Next state | Seen in the emulator (keys held from power-on, [0x1601] at frame 50) |
|---|---|---|
| Back (with A, the start-up pair) | 0x0B, Button Test | A + Back: 0x0B, the Button Test page |
| a volume key (both, the start-up pair) | 0x0A, Memory Test | both volume keys: 0x0A, the checksum page |
| anything else | 1, item list | Up + Left: 1; A + B: 1 |

*(code, observed)* One volume key alone does not start the test mode.

The entry state also holds a key code that is never needed *(code)*. Sub-step [0x1602] 0 clears
the screen and sets the counter [0x161C] to 4; sub-step 1 waits while Up + Left or A + B stay
held for 60 frames, then plays sfx 1; sub-step 2 counts a code of Up, Down, Left, Right in
[0x161C], going to the main menu if the code is not started by frame 120 or finished by frame
360. The test that the code is complete is "[0x161C] > 3", and since the counter starts at 4 it
passes at once. With `MYAC_WATCH=161C` the counter is written once, 4 at frame 50, and the state
changes in the same frame *(observed)*. See [Unused content](#unused-content).

The screens' text is stored in bank 0 from 0x00EE7E *(code)*. Each line is a record:

- the word 0x0309;
- an x and a y position;
- one character per word, stored as ASCII minus 0x20.

The word 0x03E7 ends a screen. That layout is inferred from the positions matching the screen. The
records hold the six screens seen above, and also text for screens never seen in the emulator.

## Graphics

*(observed)* Plain white text on a medium blue background. The current menu item is drawn on a
gold bar. PASS is drawn in green. Only the Button Test (icons and colour bars) and the Video Test
(colour fields) show anything other than text.

## Sound

Only the Sound Test plays anything: the ten numbered sounds *(observed)*. They are probably taken
from the menu's own sound set *(inferred, not checked)*.

## Unused content

The text table holds three Button Test screens that were never shown in the emulator *(code; the
records start at 0x00EF45, 0x00EFA6 and 0x00F022)*:

- **"BUTTON TEST" mode menu:** "Select the mode:", "1. Free Mode", "2. Order Mode", "Press the B
  button to exit".
- **Free Mode:** "Press the button freely:", "Controler:" (sic), "Button:", "Press and hold the B
  button for 2 second to exit."
- **Order Mode:** "Press the button orderly:", "Controler:", "Button:", "Result:", and the same
  exit line.

The "Button Test" item goes straight to the icon screen, whose heading comes from another record,
"ROM Test:" with "Press the B button to exit" (0x00F0F0). So it seems the mode menu was dropped or
skipped, and the Free Mode behaviour (hold B to leave) was kept under a "ROM Test" heading
*(inferred)*. The "ROM Test: PASS" heading on a button screen may be a mistake in the test
program. No code path to the three screens was found, but none was looked for in depth.

**Dormant key code.** As described under [Screens and modes](#screens-and-modes), the entry
state has a key sequence (hold the start-up keys, then Up, Down, Left, Right between frames 120
and 360) that would have had to be entered before the test mode opened. Because its counter
[0x161C] starts at 4, the completion check passes on the first frame and the sequence is never
asked for *(code 0x076811; observed with `MYAC_WATCH=161C`)*. Whether a real unit's test mode was
once locked behind the code is *(inferred)*.

## Notes for ports

- The checksums give a quick way to check a dump: all eight banks should show PASS. The sums above
  are for the dump this project uses.
- Exit powers the system off. A port with no power-off should treat it as "quit".
- The Button Test is also a quick check of a port's key mapping. The volume keys light the 2nd and
  3rd small icons, and Back lights the 4th.

## Open questions

- Which input lights the first of the four small icons? Perhaps port C bit 12, which the menu
  polls only when 0x215D bit 0 is set, or a line on another port.
- "ROM Test: PASS" on the Button Test screen reads one word, at segment [0x0607]:0xFFF9 of a bank
  (above). Which bank and segment, and what the word is compared with, were not traced.
- Is there any way to reach the Free Mode / Order Mode screens?
- Where are the expected checksums stored (perhaps the word at 0xFFFE of each bank's last segment, which the
  checksum code saves in 0x0605; *inferred*), and what does a failing bank show?
