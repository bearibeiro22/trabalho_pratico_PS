/*
 * Gera o ficheiro binario de medicoes (registos Sample consecutivos).
 *
 * Uso: ./gen_wearables <samples_per_participant> <num_participants> <output_file>
 */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "generate_samples.h"

// A chamada write pode escrever menos bytes do que os pedidos:
// repetimos ate escrever tudo.
static int write_all(int fd, const void *buf, size_t size){
    const char *p = buf;
    while(size > 0){
        ssize_t w = write(fd, p, size);
        if(w < 0)
            return -1;
        p += w;
        size -= w;
    }
    return 0;
}

int main(int argc, char *argv[]){
    if(argc != 4){
        printf("Uso: %s <samples_per_participant> <num_participants> <output_file>\n", argv[0]);
        return 1;
    }
    int samples_per_participant = atoi(argv[1]);
    int num_participants = atoi(argv[2]);
    char *path = argv[3];
    int num_samples = samples_per_participant * num_participants;

    // 1. Gerar todas as amostras em memoria.
    Sample *samples = malloc(num_samples * sizeof(Sample));
    if(samples == NULL){
        perror("malloc");
        return 1;
    }
    generate_samples(samples_per_participant, num_participants, samples);

    // 2. Escrever o vetor, tal como esta em memoria, no ficheiro.
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if(fd < 0){
        perror("open");
        return 1;
    }
    if(write_all(fd, samples, num_samples * sizeof(Sample)) < 0){
        perror("write");
        return 1;
    }
    close(fd);
    free(samples);

    printf("Ficheiro %s gerado: %d participantes x %d amostras por participante = %d amostras\n",
           path, num_participants, samples_per_participant, num_samples);
    return 0;
}
