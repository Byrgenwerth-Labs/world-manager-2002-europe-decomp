"""The instructions of vector unit 0 and the 128-bit ones as the original's assembler writes them: text(word), or None for any other instruction.

tools/match_dis.h has the same for the C tools: change both. `python tools/ee.py --test` has every such instruction of the executable assembled again, by the
original's assembler, and compares the words."""
import re
import struct
import sys

REG = "zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra".split()
UPPER = {28: "mulq", 29: "maxi", 30: "muli", 31: "minii", 32: "addq", 33: "maddq", 34: "addi", 35: "maddi", 36: "subq", 37: "msubq", 38: "subi", 39: "msubi",
         40: "add", 41: "madd", 42: "mul", 43: "max", 44: "sub", 45: "msub", 46: "opmsub", 47: "mini"}
BROADCAST = ("add", "sub", "madd", "msub", "max", "mini", "mul")
INTEGER = {48: "iadd", 49: "isub", 50: "iaddi", 52: "iand", 53: "ior"}
ACCUMULATOR = {28: "mulaq", 30: "mulai", 32: "addaq", 33: "maddaq", 34: "addai", 35: "maddai", 36: "subaq", 37: "msubaq", 38: "subai", 39: "msubai", 40: "adda", 41: "madda",
               42: "mula", 44: "suba", 45: "msuba", 46: "opmula"}
ACCUMULATOR_BC = {0: "adda", 1: "suba", 2: "madda", 3: "msuba", 6: "mula"}
ONE = {16: "itof0", 17: "itof4", 18: "itof12", 19: "itof15", 20: "ftoi0", 21: "ftoi4", 22: "ftoi12", 23: "ftoi15", 29: "abs", 48: "move", 49: "mr32"}
MMI = {8: "paddw psubw pcgtw pmaxw paddh psubh pcgth pmaxh paddb psubb pcgtb - - - - - paddsw psubsw pextlw ppacw paddsh psubsh pextlh ppach paddsb psubsb pextlb ppacb - - pext5 ppac5",
       40: "- pabsw pceqw pminw padsbh pabsh pceqh pminh - - pceqb - - - - - padduw psubuw pextuw - padduh psubuh pextuh - paddub psubub pextub qfsrv - - - -",
       9: "pmaddw - psllvw psrlvw pmsubw - - - pmfhi pmflo pinth - pmultw pdivw pcpyld - pmaddh phmadh pand pxor pmsubh phmsbh - - - - pexeh prevh pmulth pdivbw pexew prot3w",
       41: "pmadduw - - psravw - - - - pmthi pmtlo pinteh - pmultuw pdivuw pcpyud - - - por pnor - - - - - - pexch pcpyh - - pexcw -"}
MMI = {k: v.split() for k, v in MMI.items()}
TO_ONE = {"pabsw", "pabsh", "pext5", "ppac5", "pexeh", "prevh", "pexew", "prot3w", "pexch", "pcpyh", "pexcw"}
SHIFTS = {52: "psllh", 54: "psrlh", 55: "psrah", 60: "psllw", 62: "psrlw", 63: "psraw"}


def vector(w):
    """An instruction of the coprocessor 2"""
    rs, t, s, d, fn = w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w >> 6 & 31, w & 63
    if not w >> 25 & 1:
        name = {1: "qmfc2", 2: "cfc2", 5: "qmtc2", 6: "ctc2"}.get(rs)
        return name and f"{name}{'.i' if w & 1 else ''} ${REG[t]}, $vf{s}" if name in ("qmfc2", "qmtc2") else name and f"{name}{'.i' if w & 1 else ''} ${REG[t]}, $vi{s}"
    where = "".join(c for i, c in enumerate("xyzw") if w >> 24 - i & 1)
    bc = "xyzw"[fn & 3]
    vf = lambda n, part="": f"$vf{n}{part}"
    if fn < 28:
        return f"v{BROADCAST[fn >> 2]}{bc}.{where} {vf(d)}, {vf(s)}, {vf(t, bc)}"
    if fn in UPPER:
        last = {"q": "Q", "i": "I"}.get(UPPER[fn][-1]) if fn < 40 else vf(t)
        return f"v{UPPER[fn]}.{where} {vf(d)}, {vf(s)}, {last}"
    if fn in INTEGER:
        return f"v{INTEGER[fn]} $vi{t if fn == 50 else d}, $vi{s}, " + (f"{d - 32 if d > 15 else d}" if fn == 50 else f"$vi{t}")
    if fn == 56:
        return f"vcallms 0x{(w >> 6 & 0x7FFF) << 3:X}"
    if fn == 57:
        return "vcallmsr $vi27"
    if fn < 60:
        return None
    op = d << 2 | fn & 3
    if op >> 2 in ACCUMULATOR_BC:
        return f"v{ACCUMULATOR_BC[op >> 2]}{bc}.{where} ACC, {vf(s)}, {vf(t, bc)}"
    if op in ACCUMULATOR:
        last = {"q": "Q", "i": "I"}.get(ACCUMULATOR[op][-1]) if op < 40 else vf(t)
        return f"v{ACCUMULATOR[op]}.{where} ACC, {vf(s)}, {last}"
    if op in ONE:
        return f"v{ONE[op]}.{where} {vf(t)}, {vf(s)}"
    fs, ft = "xyzw"[w >> 21 & 3], "xyzw"[w >> 23 & 3]
    return {31: f"vclipw.xyz {vf(s)}, {vf(t)}w", 47: "vnop", 52: f"vlqi.{where} {vf(t)}, ($vi{s}++)", 53: f"vsqi.{where} {vf(s)}, ($vi{t}++)", 54: f"vlqd.{where} {vf(t)}, (--$vi{s})",
            55: f"vsqd.{where} {vf(s)}, (--$vi{t})", 56: f"vdiv Q, {vf(s, fs)}, {vf(t, ft)}", 57: f"vsqrt Q, {vf(t, ft)}", 58: f"vrsqrt Q, {vf(s, fs)}, {vf(t, ft)}", 59: "vwaitq",
            60: f"vmtir $vi{t}, {vf(s, fs)}", 61: f"vmfir.{where} {vf(t)}, $vi{s}", 62: f"vilwr.{where} $vi{t}, ($vi{s})", 63: f"viswr.{where} $vi{t}, ($vi{s})",
            64: f"vrnext.{where} {vf(t)}, R", 65: f"vrget.{where} {vf(t)}, R", 66: f"vrinit R, {vf(s, fs)}", 67: f"vrxor R, {vf(s, fs)}"}.get(op)


def text(w):
    op, rs, rt, rd, sa, fn = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w >> 6 & 31, w & 63
    if op == 18:
        return vector(w)
    if op != 28:
        return None
    if fn in SHIFTS:
        return f"{SHIFTS[fn]} ${REG[rd]}, ${REG[rt]}, {sa}"
    if fn == 4:
        return f"plzcw ${REG[rd]}, ${REG[rs]}"
    if fn == 48:
        return f"pmfhl.{('lw', 'uw', 'slw', 'lh', 'sh')[sa]} ${REG[rd]}" if sa < 5 else None
    if fn == 49:
        return f"pmthl.lw ${REG[rs]}"
    name = MMI[fn][sa] if fn in MMI else "-"
    if name == "-":
        return None
    if name in ("pmfhi", "pmflo"):
        return f"{name} ${REG[rd]}"
    if name in ("pmthi", "pmtlo"):
        return f"{name} ${REG[rs]}"
    if name in ("pdivw", "pdivuw", "pdivbw"):
        return f"{name} ${REG[rs]}, ${REG[rt]}"
    if name in TO_ONE:
        return f"{name} ${REG[rd]}, ${REG[rt]}"
    if name in ("psllvw", "psrlvw", "psravw"):
        return f"{name} ${REG[rd]}, ${REG[rt]}, ${REG[rs]}"
    return f"{name} ${REG[rd]}, ${REG[rs]}, ${REG[rt]}"


def test():
    import build
    import compare
    r = compare.Retail()
    words, unknown = [], []
    for f in r.funcs + [{"address": hex(a), "size": n} for a, n, _name, code in r.elf.symbols() if code]:
        for w, in struct.iter_unpack("<I", r.elf.read(int(f["address"], 16), int(f["size"]) & ~3)):
            if w >> 26 in (18, 28):
                (words if text(w) else unknown).append(w)
    words = sorted(set(words))
    numbered = lambda s: re.sub(r"\$([a-z]\w)\b", lambda m: f"${REG.index(m[1])}" if m[1] in REG else m[0], s.replace("$zero", "$0"))       # it doesn't know the names
    source = "\t.set\tnoreorder\n\t.set\tnoat\n\t.text\nf:\n" + "".join(f"\t{numbered(text(w))}\n" for w in words)
    t = build.toolchain()
    code, out, err = build.wsl(f"D=$(mktemp -d /dev/shm/hh.XXXXXX); trap 'rm -rf \"$D\"' EXIT; cat > $D/a.s; {t['compilers']}/{t['as']} -o $D/a.o $D/a.s >&2 && cat $D/a.o", source.encode())
    if code or not out:
        print(err[:3000])
        return 1
    import stabs
    with open(build.BUILD + "/ee.o", "wb") as f:
        f.write(out)
    got = struct.unpack(f"<{len(words)}I", stabs.Elf(build.BUILD + "/ee.o").section(".text")[:4 * len(words)])
    bad = [(w, g) for w, g in zip(words, got) if w != g]
    for w, g in bad[:20]:
        print(f"{w:08x} {text(w)}: {g:08x}")
    known = sorted({text(w).split()[0].split(".")[0] for w in words})
    print(f"{len(words) - len(bad)} of {len(words)} different instructions are assembled to the same word; {len(set(unknown))} are unknown" + (": " + " ".join(f"{w:08x}" for w in sorted(set(unknown))[:12]) if unknown else ""))
    print(" ".join(known))
    return bool(bad)


if __name__ == "__main__":
    sys.exit(test() if sys.argv[1:] == ["--test"] else print(__doc__))
