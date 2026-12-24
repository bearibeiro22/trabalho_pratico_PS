#include <stdlib.h>

#include "generate_summary.h"

Summary generate_summary(int participant_id){
    srand(participant_id);   // seed fixa por participante

    Summary s;
    s.participant_id = participant_id;
    s.n_samples = 50000 + rand() % 50001;   // 50000 a 100000 amostras

    // Fracao de amostras de alerta, em por mil, conforme o participante
    // (a mesma regra usada em generate_samples):
    //   id 1, 4, 7, ... -> 0.5% a 3.4%   (risco BAIXO)
    //   id 2, 5, 8, ... -> 7% a 16.9%    (risco MEDIO)
    //   id 3, 6, 9, ... -> 25% a 39.9%   (risco ALTO)
    int per_mil;
    if(participant_id % 3 == 1)      per_mil = 5 + rand() % 30;
    else if(participant_id % 3 == 2) per_mil = 70 + rand() % 100;
    else                             per_mil = 250 + rand() % 150;

    s.n_alert = s.n_samples / 1000 * per_mil;
    s.n_tachy = s.n_alert / 2;
    s.n_brady = s.n_alert - s.n_tachy;

    s.hr_min = 40 + rand() % 10;        // ha sempre alguma bradicardia
    s.hr_max = 130 + rand() % 20;       // ha sempre alguma taquicardia
    s.hr_avg = 80 + rand() % 15;        // divisao inteira (valor inteiro)
    s.steps_total = s.n_samples * 22;   // cerca de 30% dos minutos x 75 passos

    // Nivel de risco: fracao de amostras de alerta no total das amostras.
    if(s.n_alert * 100 < s.n_samples * 5)        s.risk = 0;   // menos de 5%
    else if(s.n_alert * 100 <= s.n_samples * 20) s.risk = 1;   // de 5% a 20%
    else                                         s.risk = 2;   // mais de 20%

    return s;
}
