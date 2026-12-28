#!/bin/bash
cd "$(dirname "$0")/../relatorio" || exit 1
gnuplot <<'GP' || exit 1
set terminal pngcairo size 900,500
set output "tempos.png"
set datafile separator ","
set xlabel "Processos"
set ylabel "Tempo (s), mediana"
set logscale y
set logscale x 2
set grid
set key noenhanced
plot "< grep '^0,' resumo.csv" using 2:3 with linespoints title "io_mode 0", \
     "< grep '^1,' resumo.csv || echo 1,1,NaN" using 2:3 with linespoints title "io_mode 1"
GP
echo "criado relatorio/tempos.png"
