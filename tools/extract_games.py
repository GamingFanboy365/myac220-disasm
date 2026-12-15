#!/usr/bin/env python3
"""extract_games.py - cut one standalone, bootable flash image per game
out of your own My Arcade Go Gamer Portable dump.  CC0 1.0.

    python3 tools/extract_games.py ROM OUTDIR             # every game
    python3 tools/extract_games.py ROM OUTDIR -c 29 -c 34  # just these
    python3 tools/extract_games.py ROM OUTDIR --list       # show the plan

Each image is the 16 MiB flash bank that holds the game, with one routine
of the bank's start-up code rewritten so the bank boots straight into
that game instead of handing over to the menu.  Run one with

    build/myac220emu OUTDIR/029-ice-hockey.bin -f 3000 -o frames

(no -c or -b needed).  The images are made from your ROM: keep them out
of the repository and do not share them.

How it works (see docs/menu.md "Launching a game" and the symbol files):

  * Every bank's main_init calls boot_read_program_id.  The original
    reads 0x7841: 0x01FF means cold boot and the bank relaunches the
    menu (program 0, bank 0); otherwise it copies the program ID the menu
    left at RAM 0x0602 into the bank's own variable (0x215C in bank 0,
    0x2162 in bank 3, ...).  The routine is 57 words long and is the same
    code in all 8 banks apart from that variable's address.

  * The rewritten routine keeps a hand-off the game wrote itself, so a
    settings screen can still reboot into its game (Tennis Settings,
    program 01, relaunches program 02 with catalog 10): on a warm boot
    whose catalog [0x0412] is the game or its settings slot and whose
    program [0x0602] is one of their programs, it only copies [0x0602].
    On a cold boot, or when anything else is there (the game exiting to
    the menu leaves program 0), it writes the hand-off the menu would:
    the "CHIP" signature (by calling the bank's own handoff_signature(1)),
    [0x0412] = start catalog, [0x041C] = 0x3F (volume), [0x0602] = start
    program.  Either way it then clears 0x7841's high byte and sets bits
    5 and 6 of P_PPU_Enable 0x707F, as the menu's launcher leaves them
    (src/soc.c soc_preset_game / soc_preset_handoff).

  * Leaving a game therefore restarts it instead of showing the menu.
  * The launcher still writes the bank number to port D; a 16 MiB flash
    has no pins for those address lines, so they are ignored (the
    emulator models this: a power-of-two ROM smaller than 128 MiB
    repeats through the whole space).

  * The game starts at its settings screen (catalog 100 + N) when that
    slot exists and is in the same bank, as when it is picked from the
    menu; --no-settings starts it at catalog N.

Catalog numbers, names and banks come from docs/game-list.csv and the
menu's catalog table (bank 0 flash word 0x1CD1EE); the routine addresses
come from symbols/bankN.sym.  Nothing is copied from any other project.
"""

import argparse
import array
import csv
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BANK_WORDS = 0x800000            # 16 MiB per bank
CATALOG_TABLE = 0x1CD1EE         # bank 0 flash word, 600 entries
# Not in any menu list (wiki/README.md "Hidden games").
HIDDEN = {34: "FreeCell", 60: "Diamond Forest", 217: "Gold Miner",
          257: "Heroic Prince", 290: "Crazy Tank"}
BOXING = 45                      # its settings slot 145 shares program 0x01
ROUTINE_LEN = 57                 # words in boot_read_program_id

# boot_read_program_id as it stands in bank 3 (0x0B6D50), with the bank's
# own program-ID variable written as None (two places).  Every bank's
# copy must match this before it is patched.
TEMPLATE = [
    0xDA88, 0x2044, 0x0B08, 0x0001, 0x030D, 0x0007, 0xD203, 0x9240, 0xD2C5,
    0x9305, 0x050D, 0x0001, 0x9309, 0x7841, 0x9702, 0xD2C3, 0x9305, 0x050D,
    0x0001, 0x9702, 0x92C3, 0x9701, 0x94C3, 0x450A, 0x01FF, 0x4E0C, 0xEE01,
    0xEE00, 0x9240, 0xD319, None, 0x92C5, 0xD2C8, None, None, 0x0041,
    0x9F0F, None, 0x9305, 0x050D, 0x0001, 0x9309, 0x0602, 0x9702, 0xD2C3,
    0x9305, 0x050D, 0x0001, 0x9702, 0x92C3, 0x9701, 0x94C3, 0xD51A, None,
    0x0044, 0x9888, 0x9A90,
]
assert len(TEMPLATE) == ROUTINE_LEN


def slug(name):
    return re.sub(r"[^a-z0-9]+", "-", name.lower()).strip("-")


def sym_addr(bank, name):
    pat = re.compile(r"^([0-9A-F]{6}) %s$" % re.escape(name))
    with open(os.path.join(ROOT, "symbols", "bank%d.sym" % bank)) as f:
        for line in f:
            m = pat.match(line.rstrip("\n"))
            if m:
                return int(m.group(1), 16)
    sys.exit("symbols/bank%d.sym: no %s" % (bank, name))


def cpu_to_word(a):
    """CPU address of bank code -> flash word within the bank."""
    return a - 0x20000 if a >= 0x20000 else a


def far(op, a):
    """CALL (0xF040) / GOTO (0xFE80) far: segment in the low 6 bits."""
    return [op | (a >> 16), a & 0xFFFF]


def build_routine(bank, prog_var, catalogs, programs, start_cat, start_prog):
    """The replacement boot_read_program_id: list of words, <= 57."""
    sig = sym_addr(bank, "handoff_signature")
    code, fix = [], {}

    def emit(*w):
        code.extend(w)

    def branch(op, label):              # JE 0x5E / JNE 0x4E, forward only
        fix.setdefault(label, []).append((len(code), op))
        code.append(0)

    def here(label):
        for at, op in fix.pop(label, []):
            off = len(code) - (at + 1)
            assert 0 <= off < 64
            code[at] = (op << 8) | off

    emit(0x9311, 0x7841, 0x4309, 0x01FF)        # R1 = [0x7841]; CMP R1, 0x1FF
    branch(0x5E, "write")                       # cold boot -> write hand-off
    emit(0x9311, 0x0412, 0x4309, catalogs[0])   # R1 = [0x0412]; CMP R1, N
    branch(0x5E, "prog")
    emit(0x4309, catalogs[1])                   # CMP R1, 100 + N
    branch(0x4E, "write")
    here("prog")
    emit(0x9311, 0x0602, 0x4309, programs[0])   # R1 = [0x0602]; CMP R1, p(N)
    branch(0x5E, "keep")
    emit(0x4309, programs[1])                   # CMP R1, p(100 + N)
    branch(0x5E, "keep")
    here("write")
    emit(0x9241, 0xD2C8, *far(0xF040, sig), 0x0041)   # handoff_signature(1)
    emit(0x9309, start_cat, 0xD319, 0x0412)     # [0x0412] = start catalog
    emit(0x927F, 0xD319, 0x041C)                # [0x041C] = 0x3F
    emit(0x9309, start_prog, 0xD319, 0x0602)    # [0x0602] = start program
    here("keep")
    emit(0x9311, 0x0602, 0xD319, prog_var)      # bank's ID variable = [0x0602]
    emit(0x9311, 0x7841, 0xB309, 0x00FF, 0xD319, 0x7841)  # 0x7841 &= 0xFF
    emit(0x9311, 0x707F, 0xA309, 0x0060, 0xD319, 0x707F)  # 0x707F |= 0x60
    emit(0x9A90)                                # RETF
    assert not fix and len(code) <= ROUTINE_LEN, len(code)
    return code


def load_games(rom_words):
    def catalog_program(cat):
        v = rom_words[CATALOG_TABLE + cat] if 0 <= cat < 600 else 0xFFFF
        return None if v == 0xFFFF else v

    rows = []
    with open(os.path.join(ROOT, "docs", "game-list.csv")) as f:
        for r in csv.DictReader(f):
            rows.append((int(r["catalog"]), r["name"]))
    rows += sorted(HIDDEN.items())
    games = []
    for cat, name in rows:
        prog = catalog_program(cat)
        if prog is None:
            print("catalog %d (%s): no program in the table, skipped" % (cat, name))
            continue
        bank = prog >> 4
        # Slot 100 + N is normally a twin of N with the same program; it is
        # N's settings screen when its program differs (always 0x01, the
        # menu bank's settings code) or for Boxing (docs/menu.md).
        sprog = catalog_program(cat + 100)
        if sprog is None or sprog >> 4 != bank or (sprog == prog and cat != BOXING):
            sprog = None
        games.append(dict(catalog=cat, name=name, program=prog, bank=bank,
                          settings=cat + 100 if sprog is not None else None,
                          settings_program=sprog))
    return games


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("rom", help="your own 128 MiB dump")
    ap.add_argument("outdir", help="where to write the images (outside the repo)")
    ap.add_argument("-c", "--catalog", type=int, action="append",
                    help="only this catalog number (repeatable)")
    ap.add_argument("--no-settings", action="store_true",
                    help="start at the game itself, not its settings screen")
    ap.add_argument("--list", action="store_true", help="print the plan, write nothing")
    a = ap.parse_args()

    rom = array.array("H")
    with open(a.rom, "rb") as f:
        rom.frombytes(f.read())
    if sys.byteorder != "little":
        rom.byteswap()
    if len(rom) < 8 * BANK_WORDS:
        sys.exit("%s: expected a 128 MiB dump, got %d bytes" % (a.rom, 2 * len(rom)))

    games = load_games(rom)
    if a.catalog:
        want = set(a.catalog)
        games = [g for g in games if g["catalog"] in want]
        missing = want - {g["catalog"] for g in games}
        if missing:
            sys.exit("not a game: catalog %s" % ", ".join(map(str, sorted(missing))))

    # Check every bank's routine against the template once.
    patch_at, prog_var = {}, {}
    for b in sorted({g["bank"] for g in games}):
        at = cpu_to_word(sym_addr(b, "boot_read_program_id"))
        words = rom[b * BANK_WORDS + at: b * BANK_WORDS + at + ROUTINE_LEN]
        holes = [words[i] for i, t in enumerate(TEMPLATE) if t is None]
        bad = [i for i, t in enumerate(TEMPLATE) if t is not None and words[i] != t]
        if bad:
            sys.exit("bank %d: boot_read_program_id at 0x%06X does not match "
                     "(first difference at +%d); is this the right dump?" % (b, at, bad[0]))
        patch_at[b], prog_var[b] = at, holes[0]

    if not a.list:
        os.makedirs(a.outdir, exist_ok=True)
    for g in games:
        b = g["bank"]
        cats = [g["catalog"], g["settings"] or g["catalog"]]
        progs = [g["program"], g["settings_program"] or g["program"]]
        if a.no_settings or g["settings"] is None:
            start = (g["catalog"], g["program"])
        else:
            start = (g["settings"], g["settings_program"])
        code = build_routine(b, prog_var[b], cats, progs, *start)
        fname = "%03d-%s.bin" % (g["catalog"], slug(g["name"]))
        print("%-40s bank %d  program %03X  start catalog %3d  (%d words at 0x%06X)"
              % (fname, b, start[1], start[0], len(code), patch_at[b]))
        if a.list:
            continue
        img = rom[b * BANK_WORDS:(b + 1) * BANK_WORDS]
        img[patch_at[b]:patch_at[b] + len(code)] = array.array("H", code)
        if sys.byteorder != "little":
            img.byteswap()
        with open(os.path.join(a.outdir, fname), "wb") as f:
            img.tofile(f)
    print("%d image(s)%s" % (len(games), "" if a.list else " written to " + a.outdir))


if __name__ == "__main__":
    main()
