#!/bin/bash
# selftest.sh -- test the comparison tools and the rule checker. Run it in WSL: wsl.exe -e bash tools/selftest.sh [HARD_HITTER]
#
# Their test data (tools/test, tools/tests/rules) is code of Hard Hitter Tennis, the project these tools come from. So this makes a
# temporary folder with that project's headers, tables and executable, and with the tools of this one, and tests there. Nothing is written
# to either project. HARD_HITTER is that project's folder; the default is hard-hitter-decomp next to this one.
#
# tools/tests/planted.sh, which it runs as well, plants mistakes in a copy of the sister project: what the examples can't show. All of it takes two minutes.
ROOT=$(cd "$(dirname "$0")/.." && pwd)
HH=${1:-$(dirname "$ROOT")/hard-hitter-decomp}
[ -f "$HH/orig/SLUS_205.68" ] && [ -f "$HH/config/functions.csv" ] || { echo "no Hard Hitter project in $HH"; exit 2; }
T=$(mktemp -d /tmp/gg-selftest.XXXXXX) || exit 2
trap 'rm -rf "$T"' EXIT
cp -r "$HH/config" "$HH/include" "$T/" && cp -r "$ROOT/tools" "$T/tools" && mkdir -p "$T/orig" "$T/build" "$T/src" &&
    cp "$HH/orig/SLUS_205.68" "$T/orig/" && cp "$ROOT/tools/test/hard-hitter.h" "$T/tools/game.h" &&
    echo '{"name": "Hard Hitter Tennis", "exe": "SLUS_205.68"}' > "$T/config/game.json" && make -s -j 3 -C "$T/tools" || exit 2
"$T/build/bin/plant" > "$T/plant.txt" 2>&1 & plant=$!
"$T/build/bin/rules" --test > "$T/rules.txt" 2>&1 & rules=$!
bash "$ROOT/tools/tests/planted.sh" > "$T/planted.txt" 2>&1 & planted=$!
wait $plant; a=$?
wait $rules; b=$?
wait $planted; c=$?
tail -n 40 "$T/plant.txt" "$T/rules.txt" "$T/planted.txt"
echo "plant: exit code $a, rules --test: exit code $b, planted.sh: exit code $c"
[ $a = 0 ] && [ $b = 0 ] && [ $c = 0 ]
