#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#include "io.h"
#include "generate_summary.h"

static double now(void) {
    struct timeval t;
    gettimeofday(&t, NULL);
    return t.tv_sec + t.tv_usec / 1e6;
}

// ./teste_c5 <participantes> <processos> <io_mode>
// cada processo guarda a sua parte; no fim, o pai lê tudo e compara
int main(int argc, char *argv[]) {
    if (argc != 4 || atoi(argv[1]) <= 0 || atoi(argv[2]) <= 0) {
        printf("Uso: %s <participantes> <processos> <io_mode>\n", argv[0]);
        return 1;
    }
    int n = atoi(argv[1]), procs = atoi(argv[2]), io_mode = atoi(argv[3]);
    Summary *v = malloc(n * sizeof(Summary));
    Summary *lidos = malloc(n * sizeof(Summary));
    if (v == NULL || lidos == NULL) {
        perror("malloc");
        return 1;
    }
    for (int i = 0; i < n; i++)
        v[i] = generate_summary(i + 1);

    double t0 = now();
    if (prepare_summaries(io_mode) < 0)
        return 1;
    for (int p = 0; p < procs; p++) {
        int first = (long)p * n / procs;
        int last = (long)(p + 1) * n / procs;
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return 1;
        }
        if (pid == 0) {
            int r = first < last ? write_summaries(&v[first], last - first, io_mode) : 0;
            _exit(r < 0);
        }
    }
    for (int p = 0; p < procs; p++) {
        int status;
        wait(&status);
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
            return 1;
    }
    double t1 = now();
    if (read_summaries(lidos, n, io_mode) < 0)
        return 1;
    double t2 = now();

    printf("io_mode=%d processos=%d escrever=%.4f s ler=%.4f s %s\n",
           io_mode, procs, t1 - t0, t2 - t1,
           memcmp(v, lidos, n * sizeof(Summary)) == 0 ? "OK" : "ERRADO");
    free(v);
    free(lidos);
    return 0;
}