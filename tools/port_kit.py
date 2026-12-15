#!/usr/bin/env python3
"""port_kit.py - a per-game porting kit from your own dump.  CC0 1.0.

    python3 tools/port_kit.py ROM OUTDIR -c 29            # one game
    python3 tools/port_kit.py ROM OUTDIR                   # all 225
    python3 tools/port_kit.py ROM OUTDIR -c 29 --image --harvest 3000

The starting point for re-implementing a game on other hardware (a GBA
port, a rewrite in C, ...).  Everything written is made from your ROM
and from this repository's own notes: keep OUTDIR outside the repository
(the tool refuses to write into it) and do not share it.

Layout:

  OUTDIR/README.txt          what is here and how it was made
  OUTDIR/shared/bankN/       tools/dump_assets.py output for each bank a chosen
                             game lives in (all graphics and sound of the bank,
                             written once and shared by its games), plus
                             listing.asm, the bank's annotated disassembly
  OUTDIR/games/NNN-name/
      notes.md               generated summary: identity, entry points, code
                             size, controls (from the wiki), RAM and I/O use,
                             assets, the symbol files' notes on this game, and
                             what a port has to replace
      wiki.md                the game's wiki article (this repository's text)
      code/game.asm          the routines that belong to this game: named with
                             its prefix, or reached only from its handlers
      code/shared.asm        library and shell routines it calls that other
                             games use too
      code/routines.csv      address, name, kind, size in words, and callers
                             inside the kit, for every routine above
      ram.csv                RAM words the game's own routines read or write
                             as direct operands ([0xNNNN])
      io.csv                 I/O registers any of its routines touch directly,
                             with names from docs/memory-map.md
      assets.csv             the rows of shared/bankN/*.csv whose games column
                             names this game (sounds and songs are tied to games
                             one by one; graphics to whole resources, which
                             several games of a bank can share)
      image.bin              with --image: the bootable image that
                             tools/extract_games.py makes
      harvest/               with --harvest N: the emulator's -H output for N
                             frames of the image with scripted presses; then
                             assets.csv marks frames and sprites seen on screen

How routines are tied to a game (the same tracing tools/dump_assets.py
does): the handler labelled "; catalog N" in symbols/bankN.sym (and its
twin or settings slot 100 + N) is followed through direct CALLs.  Routines
named with the game's prefix are added with their callees, because some
are reached only through pointers.  Indirect accesses (through a pointer
register) are not in ram.csv / io.csv: those list direct operands only.

Needs build/myac220dasm (make), and build/myac220emu for --harvest.
"""

import argparse
import collections
import csv
import glob
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dump_assets as da                     # noqa: E402
import extract_games as eg                   # noqa: E402

REPO = da.REPO
LABEL_RE = re.compile(r"^([A-Za-z_][A-Za-z0-9_]*):$")
INSN_RE = re.compile(r";\s([0-9A-F]{6})((?:\s+[0-9A-F]{4})+)\s*$")
MEM_RE = re.compile(r"\[0x([0-9A-F]{4})\]")
WRITE_RE = re.compile(r"^\s*\[0x([0-9A-F]{4})\]\s*(=|\+=|-=|&=|\|=|\^=)")

PORT_NOTES = """\
What a port has to replace (docs/ppu.md, docs/spu.md, docs/hardware.md):

- **Screen:** 320x240, two TEXT (tilemap) layers plus up to 256 sprites with
  2/4/6/8 bpp characters and 16-colour palette banks; the game draws by
  meta-sprite frames (shared/bankN/gfx_*/frames) and tilemaps (maps/).
- **Sound:** the SPU driver plays songs (shared/bankN/songs.csv) on up to 16 of
  32 channels from ADPCM/PCM samples (inst/, drums/, sfx/); a port needs
  its own mixer or must pre-render the songs.
- **Timing:** the frame loop waits on the PPU's vertical blank (60 Hz).
- **Input:** port C, active low: Up 0x020, Down 0x040, Left 0x080, Right
  0x100, A 0x200, B 0x400, Back 0x800; the shell turns them into key codes
  (docs/menu.md).
- **The shell:** library routines in code/shared.asm (sprites, palettes, fades,
  text, sound calls, the exit dialog, the hand-off) are common to every game;
  porting them once serves all games of a port.
- **For a GBA in particular:** 240x160 screen against 320x240 (scale or
  re-lay the screen), 256 KB of external work RAM and 96 KB of VRAM, a 32 MiB
  cartridge window, and the ARM CPU: the u'nSP code has to be rewritten or
  translated ahead of time; the routines here are what to translate.
"""


def canon(c):
    """Catalog twins: slot 1xx/3xx/5xx is the twin (or settings screen) of
    slot N - 100 (docs/menu.md)."""
    return c - 100 if (c // 100) % 2 == 1 else c


def slug(name):
    return re.sub(r"[^a-z0-9]+", "-", name.lower()).strip("-")


class BankInfo:
    """Code trace, listing blocks and the bank's asset index for one bank."""

    def __init__(self, n, raw, listing_path):
        self.n = n
        self.bank = da.Bank(raw, n)
        self.syms = da.Symbols(os.path.join(REPO, "symbols", "bank%d.sym" % n),
                               menu_screens=(n == 0))
        self.code = da.Code(self.bank, self.syms)
        self.by_name = {v: k for k, v in self.syms.labels.items()}
        self.owner_reach = {e: (cats, self.code.reach(e))
                            for e, cats in self.syms.owner.items() if e in self.code.funcs}
        self.games_of = collections.defaultdict(set)      # routine -> canonical catalogs
        for e, (cats, r) in self.owner_reach.items():
            for f in r:
                self.games_of[f].update(canon(c) for c in cats)
        self.callers = collections.defaultdict(set)
        for e, f in self.code.funcs.items():
            for t in f["calls"]:
                self.callers[t].add(e)
        self.blocks = self._split(listing_path)
        self.paragraphs = self._sym_paragraphs()

    def _split(self, path):
        """listing.asm -> {entry address: (lines, size in words)}."""
        entries = {self.syms.labels[e]: e for e in self.code.funcs if e in self.syms.labels}
        blocks, cur, pending, size = {}, None, [], 0
        with open(path) as f:
            for line in f:
                line = line.rstrip("\n")
                m = LABEL_RE.match(line)
                if m and m.group(1) in entries:
                    if cur is not None:
                        blocks[cur] = (blocks[cur][0], size)
                    cur, size = entries[m.group(1)], 0
                    blocks[cur] = (pending + [line], 0)
                    pending = []
                    continue
                if line.startswith(";") or not line.strip():
                    pending.append(line)
                    continue
                if cur is None:
                    pending = []
                    continue
                blocks[cur][0].extend(pending)
                pending = []
                blocks[cur][0].append(line)
                im = INSN_RE.search(line)
                if im:
                    size += len(im.group(2).split())
        if cur is not None:
            blocks[cur] = (blocks[cur][0], size)
        return blocks

    def _sym_paragraphs(self):
        """The '# --- ... ---' notes of the bank's symbol file."""
        paras, cur = [], None
        with open(os.path.join(REPO, "symbols", "bank%d.sym" % self.n)) as f:
            for line in f:
                s = line.rstrip("\n")
                if s.startswith("# ---"):
                    cur = [s]
                    if s.rstrip().endswith("---") and len(s.strip()) > 8:
                        paras.append(cur)
                        cur = None
                elif cur is not None and s.startswith("#"):
                    cur.append(s)
                    if s.rstrip().endswith("---"):
                        paras.append(cur)
                        cur = None
                else:
                    cur = None
        return ["\n".join(p) for p in paras]


def io_names():
    """I/O register names and roles from docs/memory-map.md section 2."""
    out = {}
    row = re.compile(r"^\|\s*0x(7[0-9A-F]{3})(?:[–-]0x(7[0-9A-F]{3}))?\s*\|\s*([^|]*)\|\s*([^|]*)\|")
    with open(os.path.join(REPO, "docs", "memory-map.md")) as f:
        for line in f:
            m = row.match(line)
            if not m:
                continue
            a = int(m.group(1), 16)
            b = int(m.group(2), 16) if m.group(2) else a
            for x in range(a, b + 1):
                out.setdefault(x, (m.group(3).strip(), m.group(4).strip()))
    return out


def wiki_section(text, title):
    m = re.search(r"^## %s\s*$(.*?)(?=^## |\Z)" % re.escape(title), text, re.M | re.S)
    return m.group(1).strip() if m else ""


def game_routines(bi, g):
    """(set of game routines, set of shared routines, handler entries, prefixes)."""
    want = {canon(g["catalog"])}
    handlers = [e for e, (cats, _) in bi.owner_reach.items()
                if want & {canon(c) for c in cats}]
    if g["settings"] is not None:
        handlers += [e for e, (cats, _) in bi.owner_reach.items()
                     if g["settings"] in cats and e not in handlers]
    prefixes = set()
    for e in handlers:
        nm = bi.syms.labels.get(e, "")
        if nm.endswith("_main"):
            prefixes.add(nm[:-5])
        elif nm.startswith("screen_"):
            pass
        elif "_" in nm:
            prefixes.add(nm.split("_")[0])
    roots = set(handlers)
    for e in bi.code.funcs:
        nm = bi.syms.labels.get(e, "")
        if any(nm.startswith(p + "_") for p in prefixes):
            roots.add(e)
    reached = set()
    for r in roots:
        reached |= bi.code.reach(r)
    game, shared = set(), set()
    for e in reached:
        nm = bi.syms.labels.get(e, "")
        own = any(nm.startswith(p + "_") for p in prefixes) or e in handlers
        only = bi.games_of.get(e, set()) <= want
        (game if own or only else shared).add(e)
    return game, shared, handlers, sorted(prefixes)


def mem_use(bi, funcs):
    ram, io = collections.defaultdict(lambda: [0, 0, set()]), collections.defaultdict(lambda: [0, 0, set()])
    for e in sorted(funcs):
        lines = bi.blocks.get(e, ([], 0))[0]
        name = bi.syms.labels.get(e, "sub_%06X" % e)
        for line in lines:
            code = line.split(";")[0]
            if not code.strip() or code.lstrip().startswith("."):
                continue
            w = WRITE_RE.match(code)
            for m in MEM_RE.finditer(code):
                a = int(m.group(1), 16)
                tab = ram if a < 0x7000 else io if a < 0x8000 else None
                if tab is None:
                    continue
                is_w = bool(w) and int(w.group(1), 16) == a and m.start() == code.index("[")
                rec = tab[a]
                if is_w:
                    rec[1] += 1
                    if w.group(2) != "=":
                        rec[0] += 1
                else:
                    rec[0] += 1
                rec[2].add(name)
    return ram, io


def write_asm(path, bi, funcs, title):
    with open(path, "w") as f:
        f.write("; %s\n; bank %d, %d routines; made by tools/port_kit.py from your own dump\n\n"
                % (title, bi.n, len(funcs)))
        for e in sorted(funcs):
            lines = bi.blocks.get(e)
            if lines is None:
                f.write("; %06X %s: no listing block\n\n" % (e, bi.syms.labels.get(e, "?")))
                continue
            f.write("\n".join(lines[0]).rstrip() + "\n\n")


def harvest(img, outdir, frames):
    """Run the image with scripted presses and keep the emulator's -H output."""
    emu = os.path.join(REPO, "build", "myac220emu")
    presses = []
    keys = [0x200, 0x200, 0x100, 0x200, 0x080, 0x200, 0x020, 0x040, 0x400, 0x200]
    for i, f in enumerate(range(120, frames, 90)):
        k = keys[i % len(keys)]
        presses += ["-i", "C:0x%X:%d:%d" % (k, f, f + (20 if k in (0x080, 0x100, 0x020, 0x040) else 5))]
    os.makedirs(outdir, exist_ok=True)
    subprocess.run([emu, img, "-f", str(frames), "-H", outdir] + presses,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=False)
    seen = set()
    for sub in ("sprites", "metasprites"):
        for p in glob.glob(os.path.join(outdir, sub, "*.png")):
            # names are b<bank>_<address>_...; an image always runs as bank 0,
            # so match on the address alone
            seen.add(os.path.basename(p).split("_")[1])
    return seen


def asset_rows(shared_bank, cat, seen):
    rows = []
    for fn in ("graphics.csv", "sound.csv", "songs.csv"):
        p = os.path.join(shared_bank, fn)
        if not os.path.exists(p):
            continue
        with open(p) as f:
            for r in csv.DictReader(f):
                gs = {int(x) for x in (r.get("games") or "").split() if x.isdigit()}
                if canon(cat) not in {canon(x) for x in gs}:
                    continue
                kind = r.get("kind") or "song"
                fileref = r.get("file") or ""
                parts = os.path.basename(fileref).split("_")
                key = parts[1] if len(parts) > 1 else ""
                rows.append({
                    "kind": kind,
                    "file": ("../../shared/bank%s/%s" % (os.path.basename(shared_bank)[4:], fileref)) if fileref else "",
                    "address": r.get("address", ""),
                    "detail": r.get("detail") or r.get("referenced_by") or
                              ("song %s, %s events" % (r.get("song", ""), r.get("events", ""))),
                    "seen": ("yes" if key in seen else "no") if (seen is not None and kind in ("frame", "sprite")) else "",
                })
    return rows


def make_game(a, g, bi, outroot, ioname, rom):
    cat = g["catalog"]
    gdir = os.path.join(outroot, "games", "%03d-%s" % (cat, slug(g["name"])))
    os.makedirs(os.path.join(gdir, "code"), exist_ok=True)
    game, shared, handlers, prefixes = game_routines(bi, g)
    allf = game | shared

    write_asm(os.path.join(gdir, "code", "game.asm"), bi, game, "%s: routines of this game" % g["name"])
    write_asm(os.path.join(gdir, "code", "shared.asm"), bi, shared,
              "%s: shared library and shell routines it calls" % g["name"])
    words = {"game": 0, "shared": 0}
    with open(os.path.join(gdir, "code", "routines.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["address", "name", "kind", "words", "callers_in_kit"])
        for e in sorted(allf):
            kind = "game" if e in game else "shared"
            sz = bi.blocks.get(e, ([], 0))[1]
            words[kind] += sz
            w.writerow(["%06X" % e, bi.syms.labels.get(e, "sub_%06X" % e), kind, sz,
                        " ".join(sorted(bi.syms.labels.get(c, "%06X" % c) for c in bi.callers[e] & allf))])

    ram, _ = mem_use(bi, game)
    _, io = mem_use(bi, allf)
    with open(os.path.join(gdir, "ram.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["address", "reads", "writes", "routines"])
        for x in sorted(ram):
            r = ram[x]
            w.writerow(["%04X" % x, r[0], r[1], " ".join(sorted(r[2]))])
    with open(os.path.join(gdir, "io.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["address", "name", "role", "reads", "writes", "routines"])
        for x in sorted(io):
            r = io[x]
            nm, role = ioname.get(x, ("", ""))
            w.writerow(["%04X" % x, nm, role, r[0], r[1], " ".join(sorted(r[2]))])

    seen = None
    img = os.path.join(gdir, "image.bin")
    if a.image or a.harvest:
        cats = [cat, g["settings"] or cat]
        progs = [g["program"], g["settings_program"] or g["program"]]
        start = (g["settings"], g["settings_program"]) if g["settings"] is not None else (cat, g["program"])
        at = eg.cpu_to_word(eg.sym_addr(g["bank"], "boot_read_program_id"))
        base = g["bank"] * eg.BANK_WORDS
        var = [rom[base + at + i] for i, t in enumerate(eg.TEMPLATE) if t is None][0]
        code = eg.build_routine(g["bank"], var, cats, progs, *start)
        im = rom[base:base + eg.BANK_WORDS]
        im[at:at + len(code)] = eg.array.array("H", code)
        if sys.byteorder != "little":
            im.byteswap()
        with open(img, "wb") as f:
            im.tofile(f)
        if a.harvest:
            seen = harvest(img, os.path.join(gdir, "harvest"), a.harvest)
        if not a.image:
            os.remove(img)

    shared_bank = os.path.join(outroot, "shared", "bank%d" % g["bank"])
    rows = asset_rows(shared_bank, cat, seen)
    with open(os.path.join(gdir, "assets.csv"), "w", newline="") as f:
        w = csv.DictWriter(f, ["kind", "file", "address", "detail", "seen"])
        w.writeheader()
        w.writerows(rows)

    wiki = glob.glob(os.path.join(REPO, "wiki", "games", "%03d-*.md" % cat))
    text = ""
    if wiki:
        with open(wiki[0]) as f:
            text = f.read()
        with open(os.path.join(gdir, "wiki.md"), "w") as f:
            f.write(text)

    kinds = collections.Counter(r["kind"] for r in rows)
    keys = [g["name"].lower(), g["name"].lower().replace(" ", "")] + [p.lower() for p in prefixes]
    paras = [p for p in bi.paragraphs if any(k and k in p.lower() for k in keys)]
    with open(os.path.join(gdir, "notes.md"), "w") as f:
        f.write("# %s: porting notes\n\n" % g["name"])
        f.write("Generated by tools/port_kit.py from your own dump and this repository's symbol files "
                "and wiki. Addresses are bank-%d CPU word addresses (docs/memory-map.md).\n\n" % g["bank"])
        f.write("## Identity\n\n")
        f.write("| | |\n|---|---|\n")
        f.write("| Catalog | %d |\n| Program | 0x%02X |\n| Bank | %d |\n" % (cat, g["program"], g["bank"]))
        if g["settings"] is not None:
            f.write("| Settings screen | catalog %d, program 0x%02X (in this bank) |\n"
                    % (g["settings"], g["settings_program"]))
        f.write("| Handlers | %s |\n" % (", ".join("`%s` 0x%06X" % (bi.syms.labels.get(e, "?"), e)
                                                 for e in sorted(handlers)) or "none found"))
        f.write("| Name prefix | %s |\n\n" % (", ".join("`%s_`" % p for p in prefixes) or "none"))
        f.write("## Code\n\n")
        f.write("- code/game.asm: %d routines, %d words.\n" % (len(game), words["game"]))
        f.write("- code/shared.asm: %d routines, %d words (shared with other games; port once).\n"
                % (len(shared), words["shared"]))
        f.write("- Direct RAM operands in the game's own routines: %d words (ram.csv); "
                "I/O registers touched: %d (io.csv).\n\n" % (len(ram), len(io)))
        ctl = wiki_section(text, "Controls")
        if ctl:
            f.write("## Controls (from wiki.md)\n\n%s\n\n" % ctl)
        pn = wiki_section(text, "Notes for ports")
        if pn:
            f.write("## Notes for ports (from wiki.md)\n\n%s\n\n" % pn)
        f.write("## Assets (assets.csv)\n\n")
        if rows:
            f.write("| Kind | Count |\n|---|---|\n")
            for k, n in sorted(kinds.items()):
                f.write("| %s | %d |\n" % (k, n))
            f.write("\nGraphics are listed for every resource the game's code loads; a resource can be "
                    "shared by several games of the bank, so not every frame in it is this game's.")
            if seen is not None:
                f.write(" The `seen` column marks frames and sprites drawn in a %d-frame emulator run "
                        "with scripted presses (harvest/)." % a.harvest)
            f.write("\n\n")
        else:
            f.write("No asset rows name this game.\n\n")
        if paras:
            f.write("## From the symbol files\n\n```\n%s\n```\n\n" % "\n\n".join(paras))
        f.write("## Porting\n\n" + PORT_NOTES)
    return gdir, len(game), len(shared)


def main():
    ap = argparse.ArgumentParser(description="Per-game porting kit (see the docstring).")
    ap.add_argument("rom", help="your own 128 MiB dump")
    ap.add_argument("outdir", help="output directory (outside the repository)")
    ap.add_argument("-c", "--catalog", type=int, action="append", help="only this catalog (repeatable)")
    ap.add_argument("--image", action="store_true", help="also write the bootable image")
    ap.add_argument("--harvest", type=int, default=0, metavar="FRAMES",
                    help="run the image this many frames with scripted presses and keep what it draws")
    a = ap.parse_args()

    out = os.path.realpath(a.outdir)
    if out == REPO or out.startswith(REPO + os.sep):
        sys.exit("refusing to write into the repository (%s): ROM-derived files stay outside it" % REPO)
    dasm = os.path.join(REPO, "build", "myac220dasm")
    if not os.path.exists(dasm) or (a.harvest and not os.path.exists(os.path.join(REPO, "build", "myac220emu"))):
        sys.exit("build the tools first: make")

    rom = eg.array.array("H")
    with open(a.rom, "rb") as f:
        rom.frombytes(f.read())
    if sys.byteorder != "little":
        rom.byteswap()
    if len(rom) < 8 * eg.BANK_WORDS:
        sys.exit("%s: expected a 128 MiB dump" % a.rom)
    games = eg.load_games(rom)
    if a.catalog:
        games = [g for g in games if g["catalog"] in set(a.catalog)]
        if len(games) != len(set(a.catalog)):
            sys.exit("not a game: one of %s" % a.catalog)

    ioname = io_names()
    os.makedirs(out, exist_ok=True)
    with open(os.path.join(out, "README.txt"), "w") as f:
        f.write(__doc__)
    for n in sorted({g["bank"] for g in games}):
        sb = os.path.join(out, "shared", "bank%d" % n)
        if not os.path.exists(os.path.join(sb, "manifest.json")):
            print("bank %d: dumping assets" % n, file=sys.stderr)
            subprocess.run([sys.executable, os.path.join(REPO, "tools", "dump_assets.py"), "--rom", a.rom,
                            "--out", os.path.join(out, "shared"), "--bank", str(n), "--quiet"], check=True)
        lst = os.path.join(sb, "listing.asm")
        if not os.path.exists(lst):
            print("bank %d: disassembling" % n, file=sys.stderr)
            subprocess.run([dasm, a.rom, "-b", str(n), "-s", os.path.join(REPO, "symbols", "bank%d.sym" % n),
                            "-o", lst], check=True, stdout=subprocess.DEVNULL)
        raw = rom[n * eg.BANK_WORDS:(n + 1) * eg.BANK_WORDS].tobytes()
        if sys.byteorder != "little":
            r2 = eg.array.array("H", raw)
            r2.byteswap()
            raw = r2.tobytes()
        bi = BankInfo(n, raw, lst)
        for g in [g for g in games if g["bank"] == n]:
            gdir, ng, ns = make_game(a, g, bi, out, ioname, rom)
            print("%-40s %4d game routines, %4d shared" % (os.path.relpath(gdir, out), ng, ns))
    print("%d kit(s) written to %s" % (len(games), out))


if __name__ == "__main__":
    main()
