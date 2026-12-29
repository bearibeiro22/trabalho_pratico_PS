# Trabalho Prático de Plataformas de Software

Grupo 11

- PG63567, Beatriz Maria Ferreira de Freitas Ribeiro
- PG63617, Mariana Silva Alves
- PG63607, Pedro Miguel Faria Gomes

Todos os comandos são corridos em Linux, a partir desta pasta.

## Compilar

    make          # cria ./analyze, ./report e ./gen_wearables
    make clean    # apaga os programas compilados

## Exemplo rápido

    ./gen_wearables 1000 10 teste.bin     # 10 participantes, 1000 amostras cada
    ./analyze teste.bin 1000 10           # guarda os resultados em summaries/
    ./report 10 relatorio.txt
    cat relatorio.txt

## Executar

    # 1ª fase (dados gerados em memória, output no ecrã)
    ./analyze <samples_per_participant> <num_participants>
    ./report <num_participants>

    # 2ª fase (input e output em ficheiros)
    ./analyze <wearable_file> <samples_per_participant> <num_participants> [num_processes] [io_mode]
    ./report <num_participants> <output_file> [io_mode]

## Ativar as otimizações

- **Otimização 1:** `num_processes` é o número de processos (por omissão, 1).
- **Otimização 2:** `io_mode` 1 ativa os acessos a ficheiros otimizados (por omissão, 0).

O `analyze` e o `report` têm de usar o mesmo `io_mode`. Exemplo com as duas:

    ./analyze teste.bin 1000 10 2 1
    ./report 10 relatorio.txt 1

## Testes e medições

    bash scripts/tests.sh               # corre os testes automáticos
    bash scripts/benchmark.sh           # mede o analyze (gera um ficheiro de 381 MB)
    bash scripts/benchmark_report.sh    # mede o report
    bash scripts/graficos.sh            # faz o gráfico (precisa do gnuplot)

Os scripts apagam a pasta `summaries/`. Os de medição substituem os resultados que
estão em `relatorio/`, que são os apresentados no relatório.

## Pastas

- `sourcecode/` e `include/`: código dos programas e header files
- `docentes/`: código fornecido pelos docentes
- `testes/`: programas de teste
- `scripts/`: testes, medições e gráfico
- `relatorio/`: resultados das medições
