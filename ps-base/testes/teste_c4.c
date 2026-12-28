#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>
#include "io.h"

// ./teste_c4 <ficheiro> <amostras_por_read>
// lê o ficheiro todo e mostra o tempo gasto
int main(int argc, char *argv[]) {
    if (argc != 3 || atoi(argv[2]) <= 0) {
        printf("Uso: %s <ficheiro> <amostras_por_read>\n", argv[0]);
        return 1;
    }
    int block = atoi(argv[2]);
    Sample *buf = malloc(block * sizeof(Sample));
    if (buf == NULL) {
        perror("malloc");
        return 1;
    }
    int fd = open_samples(argv[1], 0, 1);
    if (fd < 0)
        return 1;

    struct timeval start, end;
    long total = 0, hr_sum = 0;
    int n;

    gettimeofday(&start, NULL);
    while ((n = read_samples(fd, buf, block)) > 0) {
        for (int i = 0; i < n; i++)
            hr_sum += buf[i].heart_rate;
        total += n;
    }
    gettimeofday(&end, NULL);

    double time = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1e6;
    printf("bloco=%d amostras=%ld soma_bpm=%ld tempo=%.3f s\n", block, total, hr_sum, time);

    close(fd);
    free(buf);
    return 0;
}