#!/usr/bin/env python3
"""progress.py - measure how far the myac220-disasm project has got.  CC0 1.0.

    tools/progress.py [--rom ROM] [--update-readme]

The total is a weighted sum of three areas.  The weights are read from the
"## <Area> (weight N%)" headings in PROGRESS.md and must add up to 100.

1. Disassembly (measured from your own ROM dump)
   For each flash bank 0-7 the script runs

       build/myac220dasm ROM -b N [-s symbols/bankN.sym] -o TMP/bankN.asm

   and reads the listing.  The disassembler prints a blank line before every
   routine entry: an address that is called (CALL target), a reset/IRQ vector,
   or a code address labelled in the symbol file.  So a routine entry is a
   line "LABEL:" that follows a blank line (optionally with "; comment" lines
   in between) and is followed by an instruction line.

       discovered = number of routine entries in the listing
       named      = entries whose LABEL is a name defined in symbols/bankN.sym
                    (auto names sub_XXXXXX and the default vec_* names do
                    not count)

   Score = sum(named) / sum(discovered) over all banks.  The tracer only
   follows direct calls and jumps, so "discovered" grows as more indirect
   call tables are marked with @code; the percentage can go down when that
   happens.  That is intended: it measures what is known, not a guess.

   With --update-readme the per-bank numbers are cached in PROGRESS.md as
   "<!-- disasm-cache: ... -->", so later runs without a ROM reuse them.

2. Emulator and 3. Documentation (from PROGRESS.md)
   Checklist lines under each "## ..." heading:
       - [x] done (1)     - [~] partly done (0.5)     - [ ] not done (0)
       - [n/m] counted as n/m of one item
   Score = sum of item values / number of items.

Python 3 standard library only.  No ROM data is written anywhere in the
repository: the listings go to a temporary directory and are deleted.
"""

import argparse
import datetime
import os
import re
import subprocess
import sys
import tempfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PROGRESS = os.path.join(REPO, "PROGRESS.md")
README = os.path.join(REPO, "README.md")
DASM = os.path.join(REPO, "build", "myac220dasm")
BANKS = range(8)
ROM_BYTES = 134217728

START = "<!-- progress:start -->"
END = "<!-- progress:end -->"
CACHE_RE = re.compile(r"<!-- disasm-cache:(.*?)-->", re.S)
HEAD_RE = re.compile(r"^##\s+(.+?)\s*\(weight\s+(\d+(?:\.\d+)?)%\)\s*$")
ITEM_RE = re.compile(r"^\s*[-*]\s+\[([ xX~]|\d+/\d+)\]\s+(.*)$")
LABEL_RE = re.compile(r"^([A-Za-z_.$][\w.$]*):\s*$")


# ---------- PROGRESS.md ----------

def read_progress():
    """Return (areas, text).  areas: list of dicts in file order."""
    with open(PROGRESS, encoding="utf-8") as f:
        text = f.read()
    areas, cur = [], None
    for line in text.splitlines():
        m = HEAD_RE.match(line)
        if m:
            cur = {"name": m.group(1), "weight": float(m.group(2)),
                   "heading": line[3:].strip(),
                   "items": [], "done": 0.0}
            areas.append(cur)
            continue
        if line.startswith("## "):
            cur = None
            continue
        m = ITEM_RE.match(line)
        if m and cur is not None:
            mark = m.group(1)
            if mark in "xX":
                v = 1.0
            elif mark == "~":
                v = 0.5
            elif "/" in mark:
                n, d = (int(x) for x in mark.split("/"))
                v = min(1.0, n / d) if d else 0.0
            else:
                v = 0.0
            cur["items"].append((v, m.group(2)))
            cur["done"] += v
    total_w = sum(a["weight"] for a in areas)
    if abs(total_w - 100) > 1e-6:
        sys.exit("PROGRESS.md: area weights add up to %g%%, not 100%%" % total_w)
    return areas, text


def read_cache(text):
    m = CACHE_RE.search(text)
    if not m:
        return None
    out = {"date": None, "banks": {}}
    for tok in m.group(1).split():
        k, _, v = tok.partition("=")
        if k == "date":
            out["date"] = v
        elif k.startswith("bank") and "/" in v:
            n, d = v.split("/")
            out["banks"][int(k[4:])] = (int(n), int(d))
    return out if out["banks"] else None


def write_cache(text, banks, date):
    line = "<!-- disasm-cache: date=%s %s -->" % (
        date, " ".join("bank%d=%d/%d" % (b, n, d) for b, (n, d) in sorted(banks.items())))
    if CACHE_RE.search(text):
        return CACHE_RE.sub(lambda _: line, text, count=1)
    return text.rstrip("\n") + "\n\n" + line + "\n"


# ---------- disassembly measurement ----------

def sym_names(path):
    """Names defined in a symbol file (lines 'ADDR NAME')."""
    names = set()
    if not os.path.exists(path):
        return names
    with open(path, encoding="utf-8") as f:
        for line in f:
            p = line.strip()
            if not p or p.startswith("#"):
                continue
            parts = p.split(None, 1)
            if len(parts) < 2 or not re.fullmatch(r"[0-9A-Fa-f]+", parts[0]):
                continue
            rest = parts[1]
            if rest.startswith(";") or rest.startswith("@"):
                continue
            names.add(rest.split()[0])
    return names


def count_entries(listing, names):
    """Return (named, discovered) routine entries in a listing file."""
    named = discovered = 0
    after_blank = False
    pending = None
    with open(listing, encoding="utf-8", errors="replace") as f:
        for line in f:
            line = line.rstrip("\n")
            if pending is not None:
                # an entry label must be followed by an instruction
                if line.startswith("    ") and not line.lstrip().startswith(".DW"):
                    discovered += 1
                    named += pending in names
                pending = None
            if not line.strip():
                after_blank = True
                continue
            if line.startswith(";") and after_blank:
                continue                    # comment block above an entry
            m = LABEL_RE.match(line)
            if m and after_blank:
                pending = m.group(1)
            after_blank = False
    return named, discovered


def measure(rom):
    if not os.path.exists(DASM):
        sys.exit("%s not found; run `make` first" % DASM)
    size = os.path.getsize(rom)
    if size != ROM_BYTES:
        print("warning: %s is %d bytes, expected %d" % (rom, size, ROM_BYTES),
              file=sys.stderr)
    banks = {}
    with tempfile.TemporaryDirectory(prefix="myac220-progress-") as tmp:
        for b in BANKS:            # one process at a time
            sym = os.path.join(REPO, "symbols", "bank%d.sym" % b)
            out = os.path.join(tmp, "bank%d.asm" % b)
            cmd = [DASM, rom, "-b", str(b), "-o", out]
            if os.path.exists(sym):
                cmd += ["-s", sym]
            subprocess.run(cmd, check=True, stderr=subprocess.DEVNULL)
            banks[b] = count_entries(out, sym_names(sym))
    return banks


# ---------- output ----------

def pct(x):
    return 100.0 * x


def fmt_pct(p):
    return "%.1f%%" % p if p < 10 else "%.0f%%" % p


def bar(p, width=20):
    n = int(round(p / 100.0 * width))
    return "[" + "#" * n + "-" * (width - n) + "]"


def compute(areas, banks):
    """Fill in score (0..1 or None) and detail text for each area."""
    for a in areas:
        if a["name"].lower().startswith("disassembly"):
            if banks:
                n = sum(v[0] for v in banks.values())
                d = sum(v[1] for v in banks.values())
                a["score"] = n / d if d else 0.0
                a["detail"] = "%d / %d routines named" % (n, d)
            else:
                a["score"] = None
                a["detail"] = "not measured"
            a["what"] = ("routines found by `myac220dasm` in all 8 banks "
                         "that have a name in `symbols/bankN.sym`")
        else:
            k = len(a["items"])
            a["score"] = a["done"] / k if k else 0.0
            a["detail"] = "%g / %d items" % (a["done"], k)
            a["what"] = "checklist in [PROGRESS.md](PROGRESS.md#%s)" % slug(a["heading"])
    total = sum(a["weight"] / 100.0 * (a["score"] or 0.0) for a in areas)
    return pct(total), all(a["score"] is not None for a in areas)


def slug(heading):
    s = heading.lower()
    s = re.sub(r"[^\w\- ]", "", s)
    return s.replace(" ", "-")


def readme_block(areas, total, complete, date):
    lines = [START, "## Progress", ""]
    t = "%.0f%%" % total
    lines.append("**Overall: %s** `%s`%s" % (
        t, bar(total), "" if complete else " (disassembly not measured)"))
    lines += ["", "| Area | Weight | Done | What is measured |",
              "|------|-------:|-----:|------------------|"]
    for a in areas:
        done = "not measured" if a["score"] is None else fmt_pct(pct(a["score"]))
        lines.append("| %s | %g%% | %s | %s (%s) |" % (
            a["name"], a["weight"], done, a["what"], a["detail"]))
    lines += ["", "Measured with `tools/progress.py` on %s; run it yourself with "
              "your own ROM dump (`tools/progress.py --rom ROM`)." % date, END]
    return "\n".join(lines)


def update_readme(block):
    with open(README, encoding="utf-8") as f:
        text = f.read()
    if START in text and END in text:
        i, j = text.index(START), text.index(END) + len(END)
        text = text[:i] + block + text[j:]
    else:
        text = text.rstrip("\n") + "\n\n" + block + "\n"
    with open(README, "w", encoding="utf-8") as f:
        f.write(text)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--rom", default=os.environ.get("MYAC220_ROM"),
                    help="your own ROM dump (or set MYAC220_ROM); without it "
                         "the cached disassembly numbers in PROGRESS.md are used")
    ap.add_argument("--update-readme", action="store_true",
                    help="rewrite the progress block in README.md and the "
                         "disassembly cache in PROGRESS.md")
    args = ap.parse_args()

    areas, ptext = read_progress()
    cache = read_cache(ptext)
    today = datetime.date.today().isoformat()

    if args.rom:
        banks, date = measure(args.rom), today
    elif cache:
        banks, date = cache["banks"], cache["date"] or "an unknown date"
        print("no ROM given: using disassembly numbers cached on %s" % date)
    else:
        banks, date = None, today
        print("no ROM given and no cache: disassembly not measured")

    total, complete = compute(areas, banks)

    if banks:
        print("Disassembly per bank (named / discovered routines):")
        for b, (n, d) in sorted(banks.items()):
            print("  bank %d: %5d / %5d  %s" % (b, n, d, fmt_pct(pct(n / d)) if d else "-"))
    for a in areas:
        s = "not measured" if a["score"] is None else fmt_pct(pct(a["score"]))
        print("%-24s weight %3g%%  %-12s %s" % (a["name"], a["weight"], s, a["detail"]))
    print("Total: %.1f%%  %s%s" % (total, bar(total),
                                   "" if complete else "  (disassembly not measured)"))

    if args.update_readme:
        if args.rom:
            with open(PROGRESS, "w", encoding="utf-8") as f:
                f.write(write_cache(ptext, banks, today))
        update_readme(readme_block(areas, total, complete, date))
        print("README.md updated")


if __name__ == "__main__":
    main()
