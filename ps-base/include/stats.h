#ifndef STATS_H
#define STATS_H
#include "structs.h"

typedef struct {
    Summary s;
    long hr_sum;        // soma para calcular a média no fim
} Stats;

void    stats_init(Stats *st, int participant_id);
void    stats_add(Stats *st, const Sample *v, int n);
Summary stats_finish(Stats *st);

#endif
