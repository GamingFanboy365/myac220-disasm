# Test mode (TEST MODE)

Markers used below: *(observed)* = seen in `myac220emu`; *(code)* = read from the code or ROM,
with addresses; *(inferred)* = a conclusion not checked directly.

## Overview

| | |
|---|---|
| Catalog number | 2 |
| Program ID | 0x01 |
| Flash bank | 0 (the menu bank) |
| How to reach it | hold Up + Left, A + B, A + Back, or both volume keys while the unit starts *(code 0x0A14F9–0x0A1563; Up + Left and A + B confirmed in the emulator)* |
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
- The checksum code runs from RAM 0x0400, copied there from 0x00EDC1 by 0x00EE4F, and the results
  are read back from 0x0604/0x0605 *(code; see [docs/memory-map.md](../../docs/memory-map.md))*.
  The PASS/FAIL comparison was not traced.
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

## Notes for ports

- The checksums give a quick way to check a dump: all eight banks should show PASS. The sums above
  are for the dump this project uses.
- Exit powers the system off. A port with no power-off should treat it as "quit".
- The Button Test is also a quick check of a port's key mapping. The volume keys light the 2nd and
  3rd small icons, and Back lights the 4th.

## Open questions

- Which input lights the first of the four small icons? Perhaps port C bit 12, which the menu
  polls only when 0x215D bit 0 is set, or a line on another port.
- What exactly does "ROM Test: PASS" on the Button Test screen check?
- Is there any way to reach the Free Mode / Order Mode screens?
- Where are the expected checksums stored, and what does a failing bank show?
