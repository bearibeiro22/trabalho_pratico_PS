#include "io.h"

int open_samples(const char *path, int samples, int first_participant) { return -1; }
int read_samples(int fd, Sample *buf, int n) { return -1; }
int prepare_summaries(int io_mode) { return 0; }
int write_summaries(const Summary *v, int n, int io_mode) { return 0; }
int read_summaries(Summary *v, int n, int io_mode) { return 0; }
