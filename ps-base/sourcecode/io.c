#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include "io.h"

#define SUMMARY_DIR "summaries"
#define SUMMARY_FILE "summaries/all.bin"   // ficheiro único (IO_OPT)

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

// devolve quantas amostras pedir em cada leitura, conforme o modo
int samples_per_read(int io_mode) {
    if (io_mode == IO_OPT)
        return BLOCK_SAMPLES;
    return 1;
}

// escreve em path o nome do ficheiro de um participante
static void summary_path(char *path, size_t size, int id) {
    snprintf(path, size, "%s/summary_%d.bin", SUMMARY_DIR, id);
}

// guarda n summaries de participantes seguidos no ficheiro único, cada um na posição do seu participante.
static int write_single(const Summary *v, int n) {
    int fd = open(SUMMARY_FILE, O_WRONLY);
    if (fd < 0) {
        perror(SUMMARY_FILE);
        return -1;
    }

    off_t offset = (off_t)(v[0].participant_id - 1) * sizeof(Summary);
    if (lseek(fd, offset, SEEK_SET) < 0) {
        perror("lseek");
        close(fd);
        return -1;
    }

    size_t total = (size_t)n * sizeof(Summary);
    size_t done = 0;
    while (done < total) {
        ssize_t w = write(fd, (const char *)v + done, total - done);
        if (w < 0) {
            perror("write");
            close(fd);
            return -1;
        }
        done += w;
    }
    close(fd);
    return 0;
}

// lê os summaries dos participantes 1 a n do ficheiro único.
static int read_single(Summary *v, int n) {
    int fd = open(SUMMARY_FILE, O_RDONLY);
    if (fd < 0) {
        perror(SUMMARY_FILE);
        return -1;
    }

    size_t total = (size_t)n * sizeof(Summary);
    size_t done = 0;
    while (done < total) {
        ssize_t r = read(fd, (char *)v + done, total - done);
        if (r < 0) {
            perror("read");
            close(fd);
            return -1;
        }
        if (r == 0)
            break;
        done += r;
    }
    close(fd);

    // confirma que nenhum participante ficou por escrever
    for (int i = 0; i < n; i++) {
        if ((size_t)(i + 1) * sizeof(Summary) > done || v[i].participant_id != i + 1) {
            fprintf(stderr, "%s: falta o participante %d\n", SUMMARY_FILE, i + 1);
            return -1;
        }
    }
    return 0;
}

// cria a pasta dos summaries, se ainda não existir.
int prepare_summaries(int io_mode) {
    if (mkdir(SUMMARY_DIR, 0755) < 0 && errno != EEXIST) {
        perror("mkdir");
        return -1;
    }
    if (io_mode == IO_OPT) {
        // cria o ficheiro único, vazio
        int fd = open(SUMMARY_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
            perror(SUMMARY_FILE);
            return -1;
        }
        close(fd);
    }
    return 0;
}

// guarda n summaries, cada um no ficheiro do seu participante.
int write_summaries(const Summary *v, int n, int io_mode) {
    if (io_mode == IO_OPT)
        return write_single(v, n);
    char path[64];

    for (int i = 0; i < n; i++) {
        summary_path(path, sizeof(path), v[i].participant_id);

        int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
            perror(path);
            return -1;
        }
        if (write(fd, &v[i], sizeof(Summary)) != sizeof(Summary)) {
            perror("write");
            close(fd);
            return -1;
        }
        close(fd);
    }
    return 0;
}

// lê os summaries dos participantes 1 a n para v.
int read_summaries(Summary *v, int n, int io_mode) {
    if (io_mode == IO_OPT)
        return read_single(v, n);
    char path[64];

    for (int i = 0; i < n; i++) {
        summary_path(path, sizeof(path), i + 1);

        int fd = open(path, O_RDONLY);
        if (fd < 0) {
            perror(path);
            return -1;
        }
        if (read(fd, &v[i], sizeof(Summary)) != sizeof(Summary)) {
            fprintf(stderr, "%s: ficheiro incompleto\n", path);
            close(fd);
            return -1;
        }
        close(fd);
    }
    return 0;
}