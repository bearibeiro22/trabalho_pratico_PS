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
