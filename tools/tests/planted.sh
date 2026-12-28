#!/bin/bash
# planted.sh -- plant mistakes in a copy of the sister project, and see whether tools/rules.c and tools/compare.py report them. Run it in WSL; tools/selftest.sh does.
#
# The examples of tools/tests/rules can't show everything: they are code of another game, which wasn't optimised. This is about assembly, the places of
# config/proposed.csv and config/accepted.csv, the macros and registers that only some functions may use, `volatile`, the order of the functions, addresses in two halves, texts and tables.
# Each case changes one thing in the copy, runs one tool, looks for one message, and puts everything back.
#
# The cases are written for the files of World Challenge, the sister game, so the copy is made from its decompilation (HH_PLANT, a folder in WSL; the default is
# worldchallenge-decomp next to this one), with the tools of this project but for the two files that say what is particular to a game: game.h and stabs.py.
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
PLANT=${HH_PLANT:-$(dirname "$ROOT")/worldchallenge-decomp}
EXE=$(sed -n 's/.*"exe": *"\([^"]*\)".*/\1/p' "$PLANT/config/game.json")
[ -f "$PLANT/orig/$EXE" ] || { echo "planted.sh: no $EXE in orig/"; exit 2; }
T=$(mktemp -d /tmp/gg-planted.XXXXXX) || exit 2
trap 'rm -rf "$T"' EXIT
mkdir -p "$T/orig" "$T/build/bin" "$T/kept" && cp -r "$PLANT/config" "$PLANT/include" "$PLANT/src" "$ROOT/tools" "$T/" && cp "$PLANT/orig/$EXE" "$T/orig/" &&
    { [ ! -d "$PLANT/build/obj" ] || cp -r "$PLANT/build/obj" "$T/build/"; } && cp "$PLANT/tools/game.h" "$PLANT/tools/stabs.py" "$T/tools/" && make -s -j 3 -C "$T/tools" 2>/dev/null || exit 2
cd "$T" || exit 2
EMPTY=menus/m_mn0.c TEXT=menus/mfunc.c INFO=gameinfo.c TABLES=menus/a_mn13.c OPTIONS=menus/a_mn10.c
PROPOSED=config/proposed.csv ACCEPTED=config/accepted.csv
bad=0 cases=0

# expect NAME PATTERN COMMAND...: the output of COMMAND must have a line that fits PATTERN, or with "none PATTERN" must not have one
expect() {
    local name=$1 want=$2 out no=; shift 2
    [ "$want" != "${want#none }" ] && no=1 && want=${want#none }
    out=$("$@" 2>&1); cases=$((cases + 1))
    if grep -q -- "$want" <<< "$out"; then found=1; else found=; fi
    if [ "$found" = "$no" ]; then
        bad=$((bad + 1)); echo "FAILED: $name: ${no:+not }wanted: $want"; grep '\[match\]\|CONSTANTS\|rror\|not in\|needs four' <<< "$out" | head -5 | cut -c1-250
    fi
}
# plant NAME FILE PERL PATTERN COMMAND...: change FILE with a perl expression first; it must change something
plant() {
    local name=$1 f=$2 change=$3; shift 3
    mkdir -p "kept/$(dirname "$f")"; cp "$f" "kept/$f"
    perl -0777 -i -pe "$change" "$f"
    if cmp -s "$f" "kept/$f"; then bad=$((bad + 1)); echo "FAILED: $name: nothing was planted in $f"; else expect "$name" "$@"; fi
    cp "kept/$f" "$f"
}
# upper ADDRESS VALUE: the upper half that the lui at ADDRESS of the original loads, or the number of an addiu
upper() {
    python3 - "orig/$EXE" "$1" "$2" <<'END'
import struct, sys
path, address, value = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
with open(path, "r+b") as f:
    d = f.read()
    table, n = struct.unpack_from("<I", d, 28)[0], struct.unpack_from("<H", d, 44)[0]
    for kind, offset, start, _p, size in (struct.unpack_from("<5I", d, table + 32 * i) for i in range(n)):
        if kind == 1 and start <= address < start + size:
            f.seek(address - start + offset)
            f.write(struct.pack("<H", value))
END
}
rules() { build/bin/rules "$@"; }
ASM='static inline void Invented(float *p)    \/\/ our name\n{\n    __asm__("lqc2 \$vf1, 0(%0)\\n sqc2 \$vf1, 0(%0)" : : "r"(p));\n}\n\n'
END='s/(void Init_M_MN0\(void\)\n\{\n.*?)(\n\}\n)/$1\n    '                                            # one more statement at the end of Init_M_MN0

expect "as it is" 'functions: 0 \[match\]' rules $EMPTY $TEXT $INFO $TABLES $OPTIONS

echo "assembly"
plant "an invented inline function of a .c file" src/$EMPTY "s/(?=\/\*\n=+\nInit_M_MN0\n)/$ASM/" 'Invented: R18 \[match\]' rules $EMPTY
plant "assembly that C could give" src/$EMPTY "$END"'__asm__("nop");$2/s' 'Init_M_MN0: R18 \[match\]' rules $EMPTY
plant "the same on the list of proposed places" src/$EMPTY "$END"'__asm__("nop");$2/s; system q(echo "Init_M_MN0,asm,,planted" >> config/proposed.csv)' "Init_M_MN0: R18 advisory.*waits for a decision" rules $EMPTY
sed -i '/planted$/d' $PROPOSED

echo "code that gives nothing"
plant "an unread local" src/$EMPTY 's/(void Init_M_MN0\(void\)\n\{\n)/$1    int other;\n\n    other = MenuOption;    \/\/ unused\n/' 'Init_M_MN0: R17 \[match\] local other' rules $EMPTY
plant "... that is counted and on the list, where nothing shows it" src/$EMPTY 's/(void Init_M_MN0\(void\)\n\{\n)/$1    int other = 0;\n\n    other++;    \/\/ nothing reads it\n/; system q(echo "Init_M_MN0,unread,other,planted" >> config/accepted.csv)' 'Init_M_MN0: R17 \[match\] local other.*the instructions are the same without it' rules $EMPTY
sed -i '/planted$/d' $ACCEPTED
plant "an empty if" src/$EMPTY "$END"'if (MenuOption) {\n    }$2/s' 'Init_M_MN0: R17 \[match\] empty if' rules $EMPTY
plant "an assignment of a variable to itself" src/$EMPTY "$END"'MenuOption = MenuOption;$2/s' 'Init_M_MN0: R17 \[match\] .MenuOption = MenuOption. assigns a value to itself' rules $EMPTY
plant "... that is on the list, where nothing shows it" src/menus/m_mn13.c 's/(Func_DoGoalScorerHome\(short [^{]*\{.*?    lines = 0;\n)/$1    \/\/ the compiler drops this\n    lines = lines;\n/s; system q(echo "Func_DoGoalScorerHome,itself,lines = lines,planted" >> config/accepted.csv)' 'Func_DoGoalScorerHome: R17 \[match\] .*the instructions are the same without it' rules menus/m_mn13.c
sed -i '/planted$/d' $ACCEPTED
plant "... and without a comment" src/gamecode/ko4_ball.c 's/compiler drops/compiler forgets/' 'post_angle_fine_right: R17 \[match\] .*needs a comment' rules gamecode/ko4_ball.c
for list in $PROPOSED $ACCEPTED; do
    plant "code behind a return where nothing shows it ($list)" src/$EMPTY "$END"'return;    \/\/ the rest is never reached\n\n    MenuOption = 0;$2/s; system q(echo "Init_M_MN0,return,,planted" >> '"$list)" 'Init_M_MN0: R17 \[match\]' rules $EMPTY
    sed -i '/planted$/d' $list
    plant "an entry that nothing needs ($list)" $list 's/\z/Init_M_MN0,unread,i,planted\n/' "Init_M_MN0: R17 \[match\] $list has" rules $EMPTY
    plant "an entry for a function that the game hasn't got ($list)" $list 's/\z/Invented,unread,i,planted\n/' 'needs four fields' rules $EMPTY
done
plant "an empty macro that isn't on a list" src/$EMPTY 's/(#include "common\.h"\n)/$1#define NOTHING() while (0) { }\n/; '"$END"'NOTHING();$2/s' 'Init_M_MN0: R17 \[match\] a macro that gives an empty ' rules $EMPTY
plant "a volatile local" src/$INFO 's/(EnterGameInfoT \*CreateEnterInfo\(void\)\n\{\n)/$1    volatile int i;    \/\/ volatile: planted\n/' 'CreateEnterInfo: R17 \[match\] volatile local' rules $INFO

echo "the size of a number, which gives an offset its member"
plant "an offset into 64-bit numbers" src/$EMPTY "$END"'MenuOption = *(int *) ((char *) GetExitInfo() + 4408);$2/s' 'Init_M_MN0: R4 \[match\].*TallyAreas\[0\]\.Grid\[0\]\[2\]' rules $EMPTY
plant "an offset into 32-bit numbers" src/$EMPTY "$END"'MenuOption = *(int *) ((char *) \&StoreImage + 8);$2/s' 'Init_M_MN0: R4 \[match\].*vifcode\[2\]' rules $EMPTY

echo "registers, macros and volatile"
plant "a register in a function that isn't on the list" src/$EMPTY "$END"'*D4_QWC = 0;$2/s' 'Init_M_MN0: R17 \[match\] D4_QWC: only the functions' rules $EMPTY
plant "... and in one that is on it" src/$EMPTY "$END"'*D4_QWC = 0;$2/s; system q(echo "Init_M_MN0,uses,D4_QWC,planted" >> config/accepted.csv)' 'none R17 \[match\]' rules $EMPTY
sed -i '/planted$/d' $ACCEPTED
plant "sync.l in such a function" src/$EMPTY "$END"'SYNC();$2/s' 'Init_M_MN0: R17 \[match\] SYNC: only the functions' rules $EMPTY
plant "... which is assembly without an entry, too" src/$EMPTY "$END"'SYNC();$2/s' 'Init_M_MN0: R18 \[match\]' rules $EMPTY
plant "a register by its address" src/$EMPTY "$END"'*(volatile u32 *) 0x1000A000 = 0;$2/s' 'Init_M_MN0: R17 \[match\] volatile' rules $EMPTY
plant "a macro of the file's own around a register" src/$EMPTY 's/(#include "common\.h"\n)/$1#define KICK() (*D4_QWC = 0)\n/' 'R17 \[match\] D4_QWC outside a function' rules $EMPTY
plant "a volatile variable with a note that isn't on the list" src/$INFO 's/\nKO_StatsT KO_Stats/\nvolatile KO_StatsT KO_Stats/; s/(\nvolatile KO_StatsT KO_Stats\[2\];)/$1    \/\/ volatile: planted/' 'R17 \[match\] volatile KO_Stats: config' rules $INFO
plant "an entry whose name its function doesn't use" $ACCEPTED 's/\z/Init_M_MN0,uses,D4_QWC,planted\n/' "Init_M_MN0: R17 \[match\] $ACCEPTED has D4_QWC" rules $EMPTY
plant "an entry that names the file, too" $ACCEPTED 's/\z/menus\/m_mn0.c:Init_M_MN0,unread,i,planted\n/' "Init_M_MN0: R17 \[match\] $ACCEPTED has" rules $EMPTY
plant "... and the wrong one" $ACCEPTED 's/\z/menus\/a_mn13.c:Init_M_MN0,unread,i,planted\n/' 'needs four fields' rules $EMPTY

echo "declarations"
plant "an extern of a variable that globals.h has" src/$EMPTY 's/(#include "common\.h"\n)/$1\nextern short Edit0;\n/' 'R2 \[match\] extern of Edit0' rules $EMPTY
plant "... and of one that no header can declare" src/$EMPTY 's/(#include "common\.h"\n)/$1\nextern short PitchType;\n/' 'none R2 \[match\]' rules $EMPTY
LATER=ReturnSecondShirtColourOrFirstShortColourDependingUponShirtDesign
expect "an extern line inside a function that is on the list" "$LATER: R17 advisory .*accepted in" rules menus/kittab.c
plant "... and one that isn't" $ACCEPTED "s/$LATER,extern,/$LATER,words,/" "$LATER: R2 \[match\] local extern of DesignColTallys" rules menus/kittab.c
plant "... that is on the list, where nothing shows it" src/$EMPTY 's/(void Init_M_MN0\(void\)\n\{\n)/$1    extern short MenuOption;    \/\/ without its size\n/; system q(echo "Init_M_MN0,extern,MenuOption,planted" >> config/accepted.csv)' 'Init_M_MN0: R17 \[match\] .*the instructions are the same without it' rules $EMPTY
sed -i '/planted$/d' $ACCEPTED

echo "order, addresses, texts and tables"
plant "two functions in the wrong order" src/$TABLES 's/(\/\*\n=+\nFunc_LoadCup\n.*?\n\}\n)\n(\/\*\n=+\nFunc_LoadLeague\n.*?\n\}\n)/$2\n$1/s' 'Func_LoadCup: R15 .*stands after Func_LoadLeague' rules $TABLES
plant "a table in another place" src/$TABLES 's/(static MENU_ITEM CupButtons\[\] = \{\n.*?\n\};\n)(.*)\z/$2$1/s' 'ORDER .*CupButtons' build/bin/match $TABLES
for tool in "python3 tools/compare.py" "build/bin/match GetTextAddr"; do
    expect "an address in two halves: $tool" 'MATCH .*GetTextAddr$' $tool
    upper 10ADC8 1C
    expect "the upper half of another address: $tool" 'DIFFERS.*GetTextAddr ' $tool
    upper 10ADC8 1B
done
for tool in "python3 tools/compare.py" "build/bin/match TacticUpdate"; do
    expect "an upper half whose lower one is behind the next jump back: $tool" 'MATCH .*TacticUpdate$' $tool
    upper 10C7F4 22
    expect "the upper half of another address there: $tool" 'DIFFERS.*TacticUpdate ' $tool
    upper 10C7F4 21
done
expect "put back" 'none DIFFERS' python3 tools/compare.py
for tool in "python3 tools/compare.py" "build/bin/match $TEXT"; do
    plant "a letter of a text: $tool" src/$TEXT 's/MISSING TEXT!!/MISSING TEXT!?/' 'DIFFERS.*GetTextAddr' $tool
    plant "a letter of a variable's text: $tool" src/$TEXT 's/abcdefg/abcdefh/' '\(DECLARE\|VALUE\).*AllowableCharacters' $tool
done
for tool in "python3 tools/compare.py" "build/bin/match $TABLES"; do
    plant "a number in a table: $tool" src/$TABLES 's/\{ 430, 184, /{ 431, 184, /' '\(DECLARE\|VALUE\|DIFFERS\).*CupButtons' $tool
    plant "a function in a table: $tool" src/$TABLES 's/I_SButIn, Func_LoadCup \}/I_SButIn, Func_LoadLeague }/' '\(DECLARE\|VALUE\|DIFFERS\).*CupButtons' $tool
    plant "a text that a table has: $tool" src/$TABLES 's/"A_MN13\.c pm01"/"A_MN13.c pm02"/' '\(DECLARE\|VALUE\|DIFFERS\|CONSTANTS\).*A_MN13' $tool
done
for tool in "python3 tools/compare.py" "build/bin/match $OPTIONS"; do
    plant "a variable of the same type: $tool" src/$OPTIONS 's/(Func_DesignCup\(HOTSPOT_ITEM \*HS_Ptr\)\n\{.*?)PitchOption = 0;\n    WindOption = 0;/$1WindOption = 0;\n    WindOption = 0;/s' 'DIFFERS.*Func_DesignCup ' $tool
done
for tool in "python3 tools/compare.py" "build/bin/match main.c"; do
    plant "a variable with another value: $tool" src/main.c 's/JustStartedProgramFlag = 1;\nshort/JustStartedProgramFlag = 2;\nshort/' '\(VALUE\|DECLARE\).*JustStartedProgramFlag' $tool
done
plant "a variable without its value, which only match reports" src/main.c 's/JustStartedProgramFlag = 1;\nshort/JustStartedProgramFlag;\nshort/' '\(VALUE\|DECLARE\).*JustStartedProgramFlag' build/bin/match main.c
plant "a variable that is missing, which only compare.py reports" src/$INFO 's/\nKO_StatsT KO_Stats\[2\];//' 'KO_Stats' python3 tools/compare.py
echo "$cases planted cases, $bad not as expected"
[ $bad = 0 ]
