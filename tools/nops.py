#!/usr/bin/env python3
"""nops.py UNIT.c [FUNCTION] -- why the assembler puts nops in front of a jump back

The assembler fills up short loops. At a jump back it walks from the jump's label onwards, block by block of its own memory,
and adds no nops when it meets another jump on the way. But it counts a block from the block's start, not from the label,
and stops when that makes more than five instructions. So a label near the end of a long block can get nops although a jump
follows close behind. A block ends at a .p2align, behind some macros of the assembler, and where its piece of memory is full,
which depends on everything in front in the file and on the C library that the assembler runs with.

Prints each place with such nops. With FUNCTION, if its size isn't the original's: puts a block end in front of each
instruction around the place, one at a time, and shows with which of them the function has the original's size.

  -labels   assemble the unit without the labels of the debug lines, and with labels where the original's records have its
            lines and blocks, and compare the code. The functions must stand in the original's order

HH_SRC and HH_BUILD as for build.py. Files go to build/nops/."""
import bisect, csv, os, re, shlex, struct, sys
import build, compare, show, stabs

WORK = os.path.join(build.ROOT, "build", "nops")
DEBUG = re.compile(rb"^(\s*\.stab|\$L(M|BB|BE|scope|text)\d*)")


def run(script):
    with open(os.path.join(build.TOP, "tools", "cc.sh"), encoding="utf-8") as f:
        text = f.read()
    code, out, err = build.wsl(f"""{text}
D=$(mktemp -d /dev/shm/hh.XXXXXX) || exit 2; trap 'rm -rf "$D"' EXIT; W={shlex.quote(build.linux_path(WORK))}
{build.settings(build.toolchain())}
hh_setup "$D" || exit 2
{script}""")
    if code:
        raise SystemExit(out.decode("utf-8", "replace") + err)


def compile_unit(unit):
    """The compiler's output for UNIT.c, in build/nops/full.s"""
    inputs = build.Inputs()
    for name, data in list(inputs.files.items()) + [("src/" + unit, inputs.unit(unit)[0])]:
        path = os.path.join(WORK, "in", name)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "wb") as f:
            f.write(data)
    run(f'cp -r "$W/in/." "$D/"; cd "$D/src"; hh_assembly {shlex.quote(unit)} full.s >"$W/log" 2>&1 || {{ cat "$W/log"; exit 1; }}; cp full.s "$W/full.s"')
    return build.read(os.path.join(WORK, "full.s")).split(b"\n")


def assemble(unit, texts):
    """[(object, {source line: address})] of assembly texts. The addresses come from a second run: with a listing the assembler
    begins a new block at every line, and has none of the nops that this is about"""
    for i, lines in enumerate(texts):
        with open(os.path.join(WORK, f"{i}.s"), "wb") as f:
            f.write(b"\n".join(lines))
    run(f"""g=$(hh_asflags {shlex.quote(unit)}); cd "$W"
for i in $(seq 0 {len(texts) - 1}); do "$as" $g -al -o list.o $i.s > $i.lst && "$as" $g -o $i.o $i.s || exit 1; done""")
    out = []
    for i in range(len(texts)):
        at = {}
        for m in re.finditer(rb"^ *(\d+) ([0-9a-f]{4,8}) [0-9A-F]+", build.read(os.path.join(WORK, f"{i}.lst")), re.M):
            at.setdefault(int(m[1]) - 1, int(m[2], 16))
        out.append((stabs.Elf(os.path.join(WORK, f"{i}.o")), at))
    return out


def function_sizes(elf):
    return {s[2]: s[1] for s in elf.symbols() if s[3]}


def nops_before(code, end):
    """How many nops stand in front of the jump that ends at END, without the one that belongs to a call before them"""
    words = struct.unpack(f"<{end // 4}I", code[:end])
    at = len(words) - 1
    while words[at] == 0:                                    # the jump's own delay slot, where the assembler fills it
        at -= 1
    first = at
    while words[first - 1] == 0:
        first -= 1
    before = words[first - 1]
    return at - first - (before >> 26 in (2, 3) or before >> 26 == 0 and before & 63 in (8, 9))


def in_text(lines):
    """For each line: is it in .text?"""
    now = before = ".text"
    for l in lines:
        m = re.match(rb"\s+\.(text|data|rdata|sdata|section\s+\S+|previous)", l)
        if m:
            now, before = (before, now) if m[1] == b"previous" else ("." + m[1].decode(), now)
        yield now == ".text"


def functions(unit):
    with open(os.path.join(build.TOP, "config", "functions.csv"), encoding="utf-8") as f:
        return [r for r in csv.DictReader(f) if r["file"] == unit]


def original_labels(unit, bare, at):
    """The text without labels, with one wherever the original's records have a line or a block"""
    exe = compare.retail_path()
    records, rows, put, n = show.cached_records(stabs.Elf(exe), exe), functions(unit), {}, 0
    start = int(rows[0]["address"], 16)
    line_at = {}
    for i, inside in enumerate(in_text(bare)):
        if inside and i in at:
            line_at.setdefault(at[i], i)
    places = sorted(line_at)
    for r in rows:
        for address, _order, kind, what in records.get(int(r["address"], 16), []):
            if kind not in ("line", "{", "}"):
                continue
            i = line_at[places[min(bisect.bisect_left(places, address - start), len(places) - 1)]]
            while re.match(rb"\s+\.set\b", bare[i - 1]):
                i -= 1
            n += 1
            put.setdefault(i, []).append(b"$OL%d:" % n)
            if kind == "line":
                put[i].append(b"\t.stabn 68,0,%d,$OL%d" % (what[0], n))
    print(f"{n} labels at the original's lines and blocks")
    return [x for i, l in enumerate(bare) for x in put.get(i, []) + [l]]


def main():
    args = [a for a in sys.argv[1:] if a != "-labels"]
    if not args or args[0].startswith("-"):
        raise SystemExit(__doc__)
    unit, only = args[0], args[1] if len(args) > 1 else None
    os.makedirs(WORK, exist_ok=True)
    full, want = compile_unit(unit), {r["name"]: int(r["size"]) for r in functions(unit)}
    name, labels, jumps, marked = "", {}, [], []
    for i, l in enumerate(full):
        marked.append(l)
        m = re.match(rb"\s+\.ent\s+(\w+)", l)
        if m:
            name = m[1].decode()
        m = re.match(rb"(\$L\d+):", l)
        if m:
            labels[m[1]] = i
        m = re.match(rb"\s+b\w*\s.*?(\$L\d+)\s*(#.*)?$", l)
        if m and m[1] in labels and only in (None, name):
            marked.append(b"JUMP_%d:" % i)                   # one more label changes nothing: see -labels
            jumps.append((i, name, labels[m[1]]))
    elf, at = assemble(unit, [marked])[0]
    sizes, code = function_sizes(elf), elf.section(".text")
    wrong = [f"{n} {s} (original {want[n]})" for n, s in sizes.items() if n in want and s != want[n]]
    print("functions with another size than the original's:", ", ".join(wrong) or "none")
    if "-labels" in sys.argv:
        bare = [l for l in full if not DEBUG.match(l)]
        none, bare_at = assemble(unit, [bare])[0]
        theirs = assemble(unit, [original_labels(unit, bare, bare_at)])[0][0]
        print("code without the labels:", "the same" if none.section(".text") == code else "different")
        print("code with the original's labels:", "the same" if theirs.section(".text") == code else "different")
    end = {s[2]: s[0] for s in elf.symbols((0, 1, 2)) if s[2].startswith("JUMP_")}
    for i, name, label in jumps:
        n = nops_before(code, end[f"JUMP_{i}"])
        if n <= 0:
            continue
        print(f"{name}: {n} nops in front of `{full[i].decode('latin-1').strip()}`, full.s line {i + 1}; its label is on line {label + 1}")
        if not only or sizes[name] == want.get(name):
            continue
        lines = [j for j in range(max(label - 40, 0), i) if re.match(rb"\s+[a-z]|\$L\d+:", full[j]) and full[j] != b"\t.p2align 2"]
        tried = assemble(unit, [full[:j] + [b"\t.p2align 2"] + full[j:] for j in lines])
        right = [j for j, (o, _) in zip(lines, tried) if function_sizes(o).get(name) == want[name]]
        print(f"    a block end was tried in front of {len(lines)} lines; the size is the original's with {len(right) or 'none'} of them")
        for j in right:
            print(f"    line {j + 1}: {full[j].decode('latin-1').strip()}")


if __name__ == "__main__":
    main()
