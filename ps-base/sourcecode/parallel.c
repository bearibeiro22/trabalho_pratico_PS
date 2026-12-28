#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include "parallel.h"
#include "io.h"
#include "stats.h"

int analyze_range(const char *file, int samples_per_participant, int first_participant, int last_participant, int io_mode) {
    int participant_count = last_participant - first_participant + 1;
    
    Summary *summaries = (Summary *) malloc(participant_count * sizeof(Summary));
    if (summaries == NULL) {
        perror("Failed to allocate memory");
        return -1;
    }

    int samples_fd = open_samples(file, samples_per_participant, first_participant);
    if (samples_fd < 0) {
        free(summaries);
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
                free(summaries);
                return -1;
            }
            stats_add(&participant_stats, &sample, 1);
        }

        summaries[participant_id - first_participant] = stats_finish(&participant_stats);
    }

    close(samples_fd);

    int result = write_summaries(summaries, participant_count, io_mode);
    free(summaries);
    return result;
}

int analyze_parallel(const char *file, int samples_per_participant, int num_participants,
                                int num_processes, int io_mode) {
    if (num_processes > num_participants) {
        num_processes = num_participants;
    }

    int result = 0;
    int children_created = 0;

    for (int process = 0; process < num_processes; process++) {
        int first_participant = process * num_participants / num_processes + 1;
        int last_participant = (process + 1) * num_participants / num_processes;

        pid_t child_pid = fork();
        if (child_pid < 0) {
            perror("fork");
            result = -1;
            break;
        }
        if (child_pid == 0) {
            int child_result = analyze_range(file, samples_per_participant, first_participant, last_participant, io_mode);
            fflush(stdout);
            if (child_result < 0) {
                _exit(1);
            }
            _exit(0);
        }
        children_created++;
    }

    for (int i = 0; i < children_created; i++) {
        int status;
        wait(&status);
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
            result = -1;
        }
    }

    return result;
}