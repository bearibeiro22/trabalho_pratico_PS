#include <stdio.h>
#include <unistd.h>
#include "parallel.h"
#include "io.h"
#include "stats.h"

void print_summary(Summary summary);

int analyze_range(const char *file, int samples_per_participant, int first_participant, int last_participant, int io_mode) {
    int samples_fd = open_samples(file, samples_per_participant, first_participant);
    if (samples_fd < 0) {
        return -1;
    }

    for (int participant_id = first_participant; participant_id <= last_participant; participant_id++) {
        Stats participant_stats;
        stats_init(&participant_stats, participant_id);

        for (int i = 0; i < samples_per_participant; i++) {
            Sample sample;
            int samples_read = read_samples(samples_fd, &sample, 1);
            if (samples_read != 1) {
                printf("Faltam amostras do participante %d\n", participant_id);
                close(samples_fd);
                return -1;
            }
            stats_add(&participant_stats, &sample, 1);
        }

        Summary summary = stats_finish(&participant_stats);
        print_summary(summary);
    }

    close(samples_fd);
    return 0;
}
int analyze_parallel(const char *file, int samples, int participants,
                     int procs, int io_mode) { return 0; }
