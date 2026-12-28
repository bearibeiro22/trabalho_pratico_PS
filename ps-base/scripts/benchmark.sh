#!/bin/bash
# uso: ./scripts/benchmark.sh   (REPS, SAMPLES, PART, PROCS e MODES mudam os valores)
cd "$(dirname "$0")/.." || exit 1
export LC_ALL=C
make -s || exit 1

REPS=${REPS:-5}
SAMPLES=${SAMPLES:-500000}
PART=${PART:-50}
PROCS=${PROCS:-"1 2 4 8 16"}
MODES=${MODES:-"0 1"}    # 0 = sem, 1 = com a otimização 2
FILE=wearables_${SAMPLES}_${PART}.bin
OUT=relatorio/tempos.csv

[ -f "$FILE" ] || ./gen_wearables "$SAMPLES" "$PART" "$FILE" || exit 1
cat "$FILE" > /dev/null  # medições com o ficheiro já em cache

echo "io_mode,procs,rep,segundos" > "$OUT"
# as repetições ficam por fora, para um momento lento não afetar uma só configuração
for r in $(seq "$REPS"); do
    for m in $MODES; do
        extra=""; [ "$m" != 0 ] && extra=$m
        for p in $PROCS; do
            rm -rf summaries   # todas as medições começam sem ficheiros antigos
            ini=$(date +%s.%N)
            ./analyze "$FILE" "$SAMPLES" "$PART" "$p" $extra > /dev/null || exit 1
            fim=$(date +%s.%N)
            t=$(awk -v a="$ini" -v b="$fim" 'BEGIN { printf "%.3f", b - a }')
            echo "$m,$p,$r,$t" | tee -a "$OUT"
        done
    done
done

# mediana de cada configuração
echo "io_mode,procs,mediana" > relatorio/resumo.csv
tail -n +2 "$OUT" | sort -t, -k1,1n -k2,2n -k4,4n | awk -F, '
    { k = $1 "," $2; if (!(k in n)) ordem[++c] = k; v[k, ++n[k]] = $4 }
    END { for (i = 1; i <= c; i++) { k = ordem[i]; m = n[k]
            printf "%s,%.3f\n", k, (v[k, int((m+1)/2)] + v[k, int(m/2)+1]) / 2 } }
' >> relatorio/resumo.csv
cat relatorio/resumo.csv