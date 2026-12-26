#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include "io.h"

// abre o ficheiro de medições e avança até à primeira amostra do participante.
// devolve o descritor do ficheiro
int open_samples(const char *path, int samples, int first_participant) {
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    // amostras dos participantes anteriores, convertidas para bytes
    off_t offset = (off_t)(first_participant - 1) * samples * sizeof(Sample);
    if (lseek(fd, offset, SEEK_SET) < 0) {
        perror("lseek");
        close(fd);
        return -1;
    }
    return fd;
}

// lê até n amostras para buf.
// devolve o número de amostras lidas (menos de n se o ficheiro acabar), ou -1.
int read_samples(int fd, Sample *buf, int n) {
    size_t total = (size_t)n * sizeof(Sample);
    size_t done = 0;

    while (done < total) {
        ssize_t r = read(fd, (char *)buf + done, total - done);
        if (r < 0) {
            perror("read");
            return -1;
        }
        if (r == 0)
            break;
        done += r;
    }
    return done / sizeof(Sample);
}

int prepare_summaries(int io_mode) { return 0; }
int write_summaries(const Summary *v, int n, int io_mode) { return 0; }
int read_summaries(Summary *v, int n, int io_mode) { return 0; }
