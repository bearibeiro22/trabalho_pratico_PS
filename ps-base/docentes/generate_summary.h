#ifndef GENERATE_SUMMARY_H
#define GENERATE_SUMMARY_H

#include "wearable_types.h"

/*
 * Devolve as estatisticas do participante participant_id (1, 2, 3, ...).
 *
 * Os dados usam rand() com uma seed que depende do participante, por isso
 * o mesmo participante tem sempre o mesmo Summary (na mesma maquina virtual).
 */
Summary generate_summary(int participant_id);

#endif
