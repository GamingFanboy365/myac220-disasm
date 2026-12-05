# Main menu: unused content

Content in flash bank 0 (the 220-in-1 menu) that the code can never show. Each entry gives the
evidence so it can be checked against your own dump with `myac220dasm` and `myac220emu`.

## White and green battery icons

The menu has three battery-shell sprites: white (sprite char 2), green (char 3) and red
(char 4). Each has a matching two-sprite record in the draw table at 0x1E6D7E, 0x1E6D86 and
0x1E6D8E. The draw routine `menu_draw_battery` (0x0A40DD) maps battery state 1, 2 and 3 to
these three records.

The battery state comes from one GPIO pin (port B bit 5). The sampler turns it into only two
values, 0xFD (OK) and 0xF7 (low). Those land in buckets 0 and 3, so the state is always 0 (no
icon) or 3 (blinking red icon). **States 1 and 2, the white and green icons, cannot be
reached.** The five-bucket threshold table (0xFC/0xFA/0xF8/0xF6) and the separate
icon colours suggest the code was written for hardware with a real battery ADC and reused
on this board.

How it works in detail: [docs/hardware.md § Battery indicator](../../docs/hardware.md#battery-indicator-menu).

| Char | Shown? |
|------|--------|
| 2, white shell | **never** |
| 3, green shell | **never** |
| 4, red shell | yes, blinking, when the battery is low |

## Developer number lists in every game bank

Each of the seven game banks (1–7) has a plain list screen of three-digit numbers, white text
on black. It appears when the bank starts without a launch request from the menu. The numbers
are the catalog numbers of the games that bank holds, for example bank 2: 031, 032, 033, 036,
046… This looks like a developer selector for testing a bank on its own.

On a retail unit the menu always passes a program ID (see [docs/menu.md](../../docs/menu.md)),
and power-on selects bank 0. **The screen should therefore never be seen.** To view it in the
emulator, run `myac220emu ROM -b N` with N from 1 to 7 and no `-g`.

Not yet checked: whether the list can be navigated to launch games. If so, it may give access to
catalog entries that no menu list reaches.
