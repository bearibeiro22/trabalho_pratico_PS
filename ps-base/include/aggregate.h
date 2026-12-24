#ifndef AGGREGATE_H
#define AGGREGATE_H
#include "structs.h"

typedef struct {
    int participants;
    int risk[3];
    double hr_avg;
    long steps_total;
    int active_id;
    int active_steps;
    Summary top[5];
    int n_top;          // pode ser menor que 5
} Report;

void aggregate(const Summary *v, int n, Report *r);
int  report_write(int fd, const Report *r);

#endif
