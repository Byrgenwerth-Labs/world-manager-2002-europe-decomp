"""pairtest.py [N]: does compare.py check every address?

Optimised code mixes the two halves of several addresses, so compare.py has to find out which halves belong together, and could pair a wrong address
with a right one. In each matching function this changes one address of the ORIGINAL at a time, in memory (a high half by 1, a low half or a $gp offset
by 4, a call by one instruction), and compares again: the function must no longer match. At most N addresses in a function (default 40), the same ones
each time. Run it after compare.py; it reads build/obj. With N = 100000, which takes all of them, it needs a few minutes. HH_JOBS as for compare.py.

A change that still matches is no mistake where the same bytes stand at the other address: FLT_MAX beside another FLT_MAX, an empty text on a zero."""
import collections
import multiprocessing
import os
import random
import struct
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import build
import compare

KIND = {compare.R_HI16: "high half", compare.R_LO16: "low half", compare.R_26: "call"}
retail = None


def change(word, kind):
    if kind == compare.R_26:
        return word & 0xFC000000 | (word + 1) & 0x3FFFFFF
    return word & 0xFFFF0000 | (word + (1 if kind == compare.R_HI16 else 4)) & 0xFFFF


def one_file(args):
    unit, most = args
    global retail
    if retail is None:
        retail = compare.Retail()
        retail.plain = retail.elf.read
    obj = compare.Obj(unit, retail)
    tried, holes = collections.Counter(), []
    for name, start, size in obj.functions():
        retail.elf.read = retail.plain
        if obj.compare(name, start, size)[0] != "match":
            continue
        base = int(retail.by_unit[(unit, name)]["address"], 16)
        spots = [x for x in sorted(obj.rel) if start <= x < start + size]
        random.seed(name)
        for off in random.sample(spots, min(most, len(spots))):
            kind = obj.rel[off][0]
            code = retail.plain(base, size)
            k = off - start
            bad = code[:k] + struct.pack("<I", change(struct.unpack_from("<I", code, k)[0], kind)) + code[k + 4:]
            retail.elf.read = lambda at, n: bad if (at, n) == (base, size) else retail.plain(at, n)
            tried[KIND.get(kind, "$gp")] += 1
            if obj.compare(name, start, size)[0] == "match":
                holes.append((unit, name, f"+0x{k:x}", KIND.get(kind, "$gp"), obj.rel[off][1]))
        retail.elf.read = retail.plain
    return tried, holes


if __name__ == "__main__":
    begin = time.time()
    most = int(sys.argv[1]) if len(sys.argv) > 1 else 40
    units = [u for u in build.sources() if os.path.exists(build.obj_path(u))]
    units.sort(key=lambda u: -os.path.getsize(os.path.join(build.SRC, u)))
    tried, holes = collections.Counter(), []
    with multiprocessing.Pool(int(os.environ.get("HH_JOBS") or 6)) as pool:
        for a, b in pool.imap_unordered(one_file, [(u, most) for u in units]):
            tried += a
            holes += b
    print(dict(tried), sum(tried.values()), "changed addresses,", len(holes), "still match", f"({time.time() - begin:.0f} s)")
    for h in sorted(holes):
        print("  ", *h)
