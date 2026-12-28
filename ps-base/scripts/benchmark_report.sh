#!/bin/bash
# mede o report com io_mode 0 e 1
cd "$(dirname "$0")/.." || exit 1
export LC_ALL=C
make -s || exit 1

REPS=${REPS:-5}
N=${N:-10000}
OUT=relatorio/tempos_report.csv
FILE=wearables_100_${N}.bin

[ -f "$FILE" ] || ./gen_wearables 100 "$N" "$FILE" || exit 1

echo "io_mode,rep,segundos" > "$OUT"
for m in 0 1; do
    rm -rf summaries
    ./analyze "$FILE" 100 "$N" 4 "$m" > /dev/null || exit 1   # cria os summaries
    for r in $(seq "$REPS"); do
        ini=$(date +%s.%N)
        ./report "$N" /dev/null "$m" || exit 1
        fim=$(date +%s.%N)
        t=$(awk -v a="$ini" -v b="$fim" 'BEGIN { printf "%.4f", b - a }')
        echo "$m,$r,$t" | tee -a "$OUT"
    done
done
rm -rf summaries
