#include <stdio.h>
#include <stdlib.h>

#include "generate_samples.h"

#define SEED 42   // seed fixa: os dados sao sempre os mesmos

/*
 * Percentagem de minutos de repouso que sao de alerta. Depende do
 * participante, para haver os tres niveis de risco:
 *   id 1, 4, 7, ... -> 1%  (risco BAIXO)
 *   id 2, 5, 8, ... -> 15% (risco MEDIO)
 *   id 3, 6, 9, ... -> 40% (risco ALTO)
 * Como so cerca de 70% dos minutos sao de repouso, a fracao total de
 * amostras de alerta fica perto de 0.7%, 10.5% e 28%.
 */
static int alert_percent(int id){
    if(id % 3 == 1) return 1;
    if(id % 3 == 2) return 15;
    return 40;
}

void generate_samples(int samples_per_participant, int num_participants, Sample *out){
    srand(SEED);

    for(int id = 1; id <= num_participants; id++){
        // O participante id comeca na posicao (id-1) * samples_per_participant.
        Sample *mine = out + (id - 1) * samples_per_participant;

        for(int t = 0; t < samples_per_participant; t++){
            mine[t].participant_id = id;
            mine[t].timestamp = t;

            if(rand() % 100 < 30){
                // 30% dos minutos: o participante anda
                mine[t].steps = 1 + rand() % 150;        // 1 a 150 passos
                mine[t].heart_rate = 90 + rand() % 60;   // 90 a 149 bpm
            }else{
                // 70% dos minutos: repouso (0 passos)
                mine[t].steps = 0;
                if(rand() % 100 < alert_percent(id)){
                    // minuto de alerta: taquicardia ou bradicardia
                    if(rand() % 2 == 0)
                        mine[t].heart_rate = 101 + rand() % 40;  // 101 a 140 bpm
                    else
                        mine[t].heart_rate = 40 + rand() % 10;   // 40 a 49 bpm
                }else{
                    mine[t].heart_rate = 55 + rand() % 40;       // 55 a 94 bpm
                }
            }
        }
    }
}
