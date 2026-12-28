## Programa report

O report está dividido em dois módulos: `report.c` trata dos argumentos e do
input/output, e `aggregate.c` calcula as estatísticas. Assim, a 1ª e a 2ª fase
usam o mesmo código de agregação e só muda a origem dos summaries.

- A média global da frequência cardíaca é ponderada pelo número de amostras.
  Como cada `hr_avg` resulta de uma divisão inteira, o valor é uma aproximação.
- Os totais usam inteiros maiores do que `int`, para evitar overflow.
- O top 5 é um vetor ordenado, atualizado a cada participante (O(N)).
- Em caso de empate fica primeiro o menor identificador.
- A escrita usa `write` num ciclo, porque pode haver escritas parciais.

## Método de medição

- Ficheiro de 763 MB (100 participantes, 500 000 amostras cada).
- Cada configuração é repetida 5 vezes e usa-se a mediana.
- O ficheiro é lido uma vez antes das medições, para estar em cache.
- O output no ecrã é descartado (`/dev/null`).
- Todas as medições são feitas na mesma VM.

## Resultados

Medições numa VM com 2 cores, 1,6 GB de RAM e sem swap. Mediana de 5 repetições.
O report foi medido com 10 000 participantes (100 amostras cada).

| Processos | analyze sem ot. 2 (s) | analyze com ot. 2 (s) |
|---|---|---|
| 1 | 39,11 | 1,44 |
| 2 | 44,89 | 0,85 |
| 4 | 53,17 | 1,08 |
| 8 | 45,45 | 1,19 |
| 16 | 29,41 | 0,89 |

report: 0,54 s sem a otimização 2 e 0,14 s com ela.

### Qual o impacto de cada uma das otimizações?

Otimização 1 (processos): com a otimização 2 ativa, passar de 1 para 2 processos
reduz o tempo de 1,44 s para 0,85 s (1,7 vezes). Acima de 2 não há ganho claro,
porque a máquina só tem 2 cores. Sem a otimização 2, os tempos variam demasiado
(29 a 65 s) para tirar uma conclusão.

Otimização 2 (acesso a ficheiros): a leitura por blocos reduz muito o número de
chamadas read, e o ficheiro único evita abrir um ficheiro por participante.

### Qual a otimização com maior impacto?

A otimização 2: com 1 processo, o analyze fica cerca de 27 vezes mais rápido.

### Seria possível melhorar mais os dois programas?

Sim. No analyze, pode testar-se o tamanho do bloco ou usar mmap, para evitar
cópias. No report, podiam evitar-se os ficheiros intermédios, enviando os
summaries diretamente do analyze, por exemplo com um pipe.
