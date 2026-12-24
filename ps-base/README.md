# Trabalho Prático de Plataformas de Software

## Compilar

    make          # cria ./analyze, ./report e ./gen_wearables
    make clean    # apaga os ficheiros gerados

## Executar

    # 1ª fase
    ./analyze <samples_per_participant> <num_participants>
    ./report <num_participants>

    # 2ª fase (procs e io_mode são opcionais)
    ./analyze <wearable_file> <samples_per_participant> <num_participants> [procs] [io_mode]
    ./report <num_participants> <output_file> [io_mode]

`io_mode`: 0 = versão base, 1 = acessos a ficheiros otimizados.

## Gerar um ficheiro de testes

    ./gen_wearables <samples_per_participant> <num_participants> <output_file>
    ./gen_wearables 1000 10 teste.bin              # pequeno, para desenvolver
    ./gen_wearables 500000 100 wearables_100.bin   # 763 MB, para as medições

## Quem mexe em quê

- **Pessoa A:** `analyze.c`, `stats.c/.h`, `parallel.c/.h`
- **Pessoa B:** `report.c`, `aggregate.c/.h`, `scripts/`
- **Pessoa C:** `structs.h`, `io.c/.h`, `Makefile`, `.gitignore`, `README.md`

`docentes/` guarda o código fornecido pelos docentes, sem alterações.
