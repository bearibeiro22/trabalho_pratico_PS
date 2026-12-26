#include "stats.h"

void stats_init(Stats *participant_stats, int participant_id) {
    (*participant_stats).hr_sum = 0;
    (*participant_stats).s.participant_id = participant_id;
    (*participant_stats).s.n_samples = 0;
    (*participant_stats).s.hr_min = 0;
    (*participant_stats).s.hr_max = 0;
    (*participant_stats).s.hr_avg = 0;
    (*participant_stats).s.steps_total = 0;
    (*participant_stats).s.n_tachy = 0;
    (*participant_stats).s.n_brady = 0;
    (*participant_stats).s.n_alert = 0;
    (*participant_stats).s.risk = 0;
}

void stats_add(Stats *participant_stats, const Sample *samples, int sample_count) {
    for (int i = 0; i < sample_count; i++) {
        int heart_rate = samples[i].heart_rate;
        int steps = samples[i].steps;

        if ((*participant_stats).s.n_samples == 0) {
            (*participant_stats).s.hr_min = heart_rate;
            (*participant_stats).s.hr_max = heart_rate;
        }
        if (heart_rate < (*participant_stats).s.hr_min) {
            (*participant_stats).s.hr_min = heart_rate;
        }
        if (heart_rate > (*participant_stats).s.hr_max) {
            (*participant_stats).s.hr_max = heart_rate;
        }

        (*participant_stats).hr_sum += heart_rate;
        (*participant_stats).s.steps_total += steps;
        (*participant_stats).s.n_samples++;

        if (steps == 0 && heart_rate > 100) {
            (*participant_stats).s.n_tachy++;
        }
        if (steps == 0 && heart_rate < 50) {
            (*participant_stats).s.n_brady++;
        }
    }
}

Summary stats_finish(Stats *participant_stats) {
    Summary summary = (*participant_stats).s;

    if (summary.n_samples == 0) {
        return summary;
    }

    summary.hr_avg = (*participant_stats).hr_sum / summary.n_samples;
    summary.n_alert = summary.n_tachy + summary.n_brady;

    if (100 * summary.n_alert < 5 * summary.n_samples) {
        summary.risk = 0;
    } else if (100 * summary.n_alert <= 20 * summary.n_samples) {
        summary.risk = 1;
    } else {
        summary.risk = 2;
    }

    return summary;
}
