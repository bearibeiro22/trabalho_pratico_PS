#ifndef IO_H
#define IO_H
#include "structs.h"

#define IO_BASE 0   // 1 Sample por read, 1 ficheiro por participante
#define IO_OPT  1   // leitura por blocos, ficheiro único
#define BLOCK_SAMPLES 4096   // amostras por read em IO_OPT (64 KB)

int open_samples(const char *path, int samples, int first_participant);
int read_samples(int fd, Sample *buf, int n);
int samples_per_read(int io_mode);
int prepare_summaries(int io_mode);
int write_summaries(const Summary *v, int n, int io_mode);
int read_summaries(Summary *v, int n, int io_mode);

#endif
