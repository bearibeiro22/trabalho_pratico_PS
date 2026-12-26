#include <stdio.h>
#include <stdlib.h>
#include "stats.h"
#include "parallel.h"
#include "io.h"
#include "generate_samples.h"   // 1ª fase

void print_summary(Summary summary) {
    printf("Participante %d\n", summary.participant_id);
    printf("  Amostras: %d\n", summary.n_samples);
    printf("  Frequencia cardiaca (bpm): min %d, max %d, media %d\n",
           summary.hr_min, summary.hr_max, summary.hr_avg);
    printf("  Total de passos: %d\n", summary.steps_total);
    printf("  Alertas: %d (taquicardia %d, bradicardia %d)\n",
           summary.n_alert, summary.n_tachy, summary.n_brady);

    if (summary.risk == 0) {
        printf("  Risco: BAIXO\n");
    } else if (summary.risk == 1) {
        printf("  Risco: MEDIO\n");
    } else {
        printf("  Risco: ALTO\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc == 4) {
        int samples_per_participant = atoi(argv[2]);
        int num_participants = atoi(argv[3]);

        if (samples_per_participant <= 0 || num_participants <= 0) {
            printf("O numero de amostras e de participantes tem de ser inteiros positivos\n");
            return 1;
        }
        if (analyze_range(argv[1], samples_per_participant, 1, num_participants, IO_BASE) < 0) {
            return 1;
        }
        return 0;
    }

    if (argc != 3) {
        printf("Usage: ./analyze <samples_per_participant> <num_participants>\n");
        return 1;
    }

    int samples_per_participant = atoi(argv[1]);
    int num_participants = atoi(argv[2]);

    if (samples_per_participant <= 0 || num_participants <= 0) {
        printf("Os dois argumentos tem de ser inteiros positivos\n");
        return 1;
    }

    Sample *all_samples = (Sample *) malloc(sizeof(Sample) * samples_per_participant * num_participants);
    if (all_samples == NULL) {
        perror("Failed to allocate memory");
        return 1;
    }

    generate_samples(samples_per_participant, num_participants, all_samples);

    for (int participant_id = 1; participant_id <= num_participants; participant_id++) {
        int first_sample = (participant_id - 1) * samples_per_participant;
        Stats participant_stats;

        stats_init(&participant_stats, participant_id);
        stats_add(&participant_stats, &all_samples[first_sample], samples_per_participant);
        print_summary(stats_finish(&participant_stats));
    }

    free(all_samples);
    return 0;
}
