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
