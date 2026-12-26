#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "io.h"

// ./teste_c2 <ficheiro> <amostras_por_participante> <participante>
int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Uso: %s <ficheiro> <amostras> <participante>\n", argv[0]);
        return 1;
    }
    int fd = open_samples(argv[1], atoi(argv[2]), atoi(argv[3]));
    if (fd < 0)
        return 1;

    Sample v[3];
    int n = read_samples(fd, v, 3);
    printf("Amostras lidas: %d\n", n);
    for (int i = 0; i < n; i++)
        printf("participante=%d minuto=%d bpm=%d passos=%d\n",
               v[i].participant_id, v[i].timestamp, v[i].heart_rate, v[i].steps);
    close(fd);
    return 0;
}