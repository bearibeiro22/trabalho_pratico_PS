#ifndef PARALLEL_H
#define PARALLEL_H

int analyze_range(const char *file, int samples, int first, int last, int io_mode);
int analyze_parallel(const char *file, int samples, int participants,
                     int procs, int io_mode);

#endif
