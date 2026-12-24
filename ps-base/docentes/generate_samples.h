#ifndef GENERATE_SAMPLES_H
#define GENERATE_SAMPLES_H

#include "wearable_types.h"

/*
 * Preenche o vetor 'out' (alocado por quem chama, com espaco para
 * num_participants * samples_per_participant amostras) com as medicoes
 * dos participantes 1 a num_participants.
 *
 * - Cada participante tem exatamente samples_per_participant amostras,
 *   em posicoes consecutivas, e os participantes estao ordenados pelo
 *   identificador.
 * - Os dados usam rand() com uma seed fixa, por isso os mesmos argumentos
 *   geram sempre o mesmo vetor (na mesma maquina virtual).
 */
void generate_samples(int samples_per_participant, int num_participants, Sample *out);

#endif
