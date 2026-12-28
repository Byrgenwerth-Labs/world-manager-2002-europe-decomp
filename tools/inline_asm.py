"""Is the assembly of the headers' inline functions the original's? Compares each one with every place where the original has it.

An inline function has no code of its own in the executable: the compiler put it into its callers. The debug info has the header's line for each
instruction there, so every place can be found, without the caller being decompiled. This script compiles each function of HEADERS that has assembly by
itself, as the only call in a function of its own, and compares the instructions of the two. Which register holds an address or a number is left to the
caller, so those are left out, and so are the ordinary instructions that the compiler moved in between.

tools/inlines.py uses the result too: it says on which lines of the original's header each function stands."""
import collections
import os
import re
import shutil
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build
import compare
import show
import stabs

HEADERS = ()                                                  # none of this game's headers has any
FOLDER = "build/inline_asm"


def pure(words):
    """The instructions that only assembly gives, without the registers that the caller chooses"""
    out = []
    for w in words:
        op = w >> 26
        if op in (30, 31) and w >> 21 & 31 == 29:            # lq and sq on the stack: the caller's own registers
            continue
        if op in (30, 31, 54, 62):                           # lq, sq, lqc2, sqc2: the address
            out.append(w & ~(31 << 21))
        elif op == 18 and not w >> 25 & 1:                   # qmfc2, qmtc2, cfc2: the number
            out.append(w & ~(31 << 16))
        elif op == 18 or op == 28 and w & 63 in (8, 9, 40, 41):
            out.append(w)
    return out


def compiled():
    """{(header, function): instructions} of ours"""
    top = os.path.join(build.ROOT, FOLDER)
    source, names = '#include "common.h"\n', []
    if not HEADERS:
        return {}
    for h in build.tree(build.SRC, build.HEADERS):                   # these two include others
        os.makedirs(os.path.join(top, "src", os.path.dirname(h)), exist_ok=True)
        shutil.copyfile(os.path.join(build.SRC, h), os.path.join(top, "src", h))
    for h in HEADERS:
        with open(os.path.join(build.SRC, h), encoding="utf-8") as f:
            text = f.read()
        source += f'#include "{h}"\n'
        for m in re.finditer(r"^static inline (\w+) (\w+)\(([^)]*)\)[^\n]*\n\{\n(.*?)^\}", text, re.M | re.S):
            if "__asm__" not in m[4]:
                continue
            args = ", ".join(re.search(r"(\w+)$", p.strip())[1] for p in m[3].split(","))
            source += f"{m[1]} only_{m[2]}({' '.join(m[3].split())})\n{{\n    {'' if m[1] == 'void' else 'return '}{m[2]}({args});\n}}\n"
            names.append((h, m[2]))
    os.makedirs(os.path.join(top, "src"), exist_ok=True)
    with open(os.path.join(top, "src", "only.c"), "w", encoding="utf-8", newline="\n") as f:
        f.write(source)
    env = {**os.environ, "HH_SRC": FOLDER + "/src", "HH_BUILD": FOLDER}
    subprocess.run([sys.executable, os.path.join(build.TOP, "tools", "build.py")], env=env, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, check=True)
    o = stabs.Elf(os.path.join(top, "obj", "only.o"))
    text, code = o.section(".text"), {}
    for start, size, name, _is_code in o.symbols():
        if name.startswith("only_"):
            code[name[5:]] = pure(struct.unpack(f"<{size // 4}I", text[start:start + size]))
    return {(h, n): code[n] for h, n in names}


def places(r, records):
    """{(header, line): [(caller, instructions)]}: every unbroken stretch of the original that comes from that line"""
    out = collections.defaultdict(list)
    for f in r.funcs:
        start, size = int(f["address"], 16), int(f["size"])
        at = {a: what for a, _j, kind, what in records.get(start, []) if kind == "line"}
        now, stretch = (0, ""), []
        for i, w in enumerate(struct.unpack(f"<{size // 4}I", r.elf.read(start, size))):
            new = at.get(start + 4 * i, now)
            if new != now and stretch:
                out[now[1], now[0]].append((f["name"], pure(stretch)))
                stretch = []
            now = new
            if now[1] in HEADERS:
                stretch.append(w)
        if stretch:
            out[now[1], now[0]].append((f["name"], pure(stretch)))
    return out


def prove(r, records):
    """{(header, line): (function, places, [callers where it differs])}. Two functions with the same code are told apart by their order; a line that has
    the code of one that was seen on an earlier line is in a function that calls it."""
    ours, theirs, out = compiled(), places(r, records), {}
    for (h, line), found in sorted(theirs.items()):
        found = [(f, code) for f, code in found if any(w >> 26 not in (30, 31) for w in code)]     # lq and sq alone copy a structure
        fits, seen = [], {x[0] for x in out.values()}
        for order, (name, mine) in enumerate((n, code) for (_h, n), code in ours.items()):
            n = len(mine)
            bad = [f for f, code in found if len(code) % n or any(code[i:i + n] != mine for i in range(0, len(code), n))]
            same = sum(len(code) // n for f, code in found if f not in bad)
            if same:
                fits.append((name in seen, -same, order, name, bad))
        if found:
            out[h, line] = (min(fits)[3], -min(fits)[1], min(fits)[4]) if fits else ("", 0, [f for f, _code in found])
    return out


def owners(r, records):
    """{(header, line): function} for every line of the original's headers that has the assembly of one of ours"""
    out = {}
    for at, (name, _same, other) in sorted(prove(r, records).items()):
        if name and not other and name not in out.values():
            out[at] = name
    return out


def main():
    r = compare.Retail()
    result, bad = prove(r, show.cached_records(r.elf, compare.retail_path())), 0
    for (h, line), (name, same, other) in sorted(result.items()):
        bad += bool(other)
        print(f"  {h}:{line:<4} {name or 'nothing of ours':<20} {same:3} places" + (f"; different in {', '.join(other)}" if other else ""))
    lost = [n for h, n in compiled() if n not in {x[0] for x in result.values()}]
    print(f"{len(result)} pieces of assembly in the headers, {sum(x[1] for x in result.values())} places identical, {bad} pieces with a difference" +
          (f"; no place has {', '.join(lost)}" if lost else ""))
    return bool(bad or lost)


if __name__ == "__main__":
    sys.exit(main())
