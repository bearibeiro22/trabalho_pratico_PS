#!/bin/bash
# uso: ./scripts/test.sh
# compila o projeto, corre os testes e mostra quantos passaram
cd "$(dirname "$0")/.." || exit 1

passed=0
failed=0
TMP=$(mktemp -d)              # pasta temporária para os ficheiros dos testes
trap 'rm -rf "$TMP"' EXIT     # apagada quando o script termina

# check <nome> <texto esperado> <comando...>
# passa se o output do comando tiver o texto esperado
check() {
    local name=$1 expected=$2
    shift 2
    local output
    output=$("$@" 2>&1)
    if grep -qF -- "$expected" <<< "$output"; then
        echo "OK      $name"
        passed=$((passed + 1))
    else
        echo "FALHOU  $name"
        echo "        esperado: $expected"
        echo "        obtido:   $output"
        failed=$((failed + 1))
    fi
}

# build <teste> <ficheiros .c...>: compila testes/<teste>.c
build() {
    local name=$1
    shift
    gcc -Wall -Iinclude -Idocentes -o "testes/$name" "testes/$name.c" "$@" || exit 1
}

echo "== Compilar"
make -s 2> "$TMP/make.log" || { cat "$TMP/make.log"; exit 1; }
build teste_c2 sourcecode/io.c
build teste_c3 sourcecode/io.c docentes/generate_summary.c
build teste_c5 sourcecode/io.c docentes/generate_summary.c
build teste_aggregate sourcecode/aggregate.c
./gen_wearables 1000 10 "$TMP/teste.bin" > /dev/null || exit 1
rm -rf summaries

echo "== Leitura das amostras"
check "ler participante 1"       "participante=1 minuto=0"  ./testes/teste_c2 "$TMP/teste.bin" 1000 1
check "ler participante 10"      "participante=10 minuto=0" ./testes/teste_c2 "$TMP/teste.bin" 1000 10
check "participante inexistente" "Amostras lidas: 0"        ./testes/teste_c2 "$TMP/teste.bin" 1000 11
check "ficheiro inexistente"     "No such file"             ./testes/teste_c2 "$TMP/nada.bin" 1000 1

echo "== Summaries"
for mode in 0 1; do
    for procs in 1 4; do
        check "guardar e ler, io_mode=$mode, $procs processos" "OK" \
              ./testes/teste_c5 100 $procs $mode
    done
done
rm summaries/summary_3.bin
check "summary em falta"         "summary_3.bin"            ./testes/teste_c3 ler 5
check "ficheiro unico curto"     "falta o participante 101" ./report 200 "$TMP/r.txt" 1

echo "== Estatisticas globais"
check "aggregate"                "OK"                       ./testes/teste_aggregate

# POR FAZER (B4), quando o analyze guardar os summaries:
#  - analyze + report com io_mode 0 e 1, e com 1, 2, 4 e 8 processos:
#    o relatório tem de ser sempre igual (comparar com cmp)
#  - menos de 5 participantes e mais processos do que participantes
#  - argumentos inválidos no analyze e no report

rm -rf summaries
echo
echo "$passed passaram, $failed falharam"
[ "$failed" -eq 0 ]