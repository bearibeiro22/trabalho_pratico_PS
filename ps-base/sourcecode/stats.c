#include "stats.h"

void stats_init(Stats *st, int participant_id) { }
void stats_add(Stats *st, const Sample *v, int n) { }
Summary stats_finish(Stats *st) { return st->s; }
