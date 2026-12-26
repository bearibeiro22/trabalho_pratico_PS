#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "io.h"
#include "generate_summary.h"

// ./teste_c3 escrever <participantes>
// ./teste_c3 ler <participantes>
int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Uso: %s escrever|ler <participantes>\n", argv[0]);
        return 1;
    }
    int n = atoi(argv[2]);
    Summary *v = malloc(n * sizeof(Summary));
    if (v == NULL) {
        perror("malloc");
        return 1;
    }

    if (strcmp(argv[1], "escrever") == 0) {
        for (int i = 0; i < n; i++)
            v[i] = generate_summary(i + 1);
        if (prepare_summaries(IO_BASE) < 0 || write_summaries(v, n, IO_BASE) < 0)
            return 1;
        printf("%d summaries guardados\n", n);
    } else {
        if (read_summaries(v, n, IO_BASE) < 0)
            return 1;
        for (int i = 0; i < n; i++) {
            Summary certo = generate_summary(i + 1);
            int igual = memcmp(&v[i], &certo, sizeof(Summary)) == 0;
            printf("participante=%d amostras=%d alertas=%d risco=%d %s\n",
                   v[i].participant_id, v[i].n_samples, v[i].n_alert, v[i].risk,
                   igual ? "OK" : "ERRADO");
        }
    }
    free(v);
    return 0;
}