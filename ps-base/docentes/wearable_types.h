#ifndef WEARABLE_TYPES_H
#define WEARABLE_TYPES_H

/* Uma medicao (um minuto de monitorizacao de um participante). */
typedef struct sample{
    int participant_id; //identificador do participante
    int timestamp;      //minutos desde o inicio do estudo
    int heart_rate;     //frequencia cardiaca (bpm)
    int steps;          //passos nesse minuto
} Sample;

/* Estatisticas de um participante. */
typedef struct summary{
    int participant_id; //identificador do participante
    int n_samples;      //numero de amostras processadas
    int hr_min;         //frequencia cardiaca minima
    int hr_max;         //frequencia cardiaca maxima
    int hr_avg;         //frequencia cardiaca media (divisao inteira)
    int steps_total;    //total de passos
    int n_tachy;        //amostras com taquicardia em repouso
    int n_brady;        //amostras com bradicardia em repouso
    int n_alert;        //amostras de alerta
    int risk;           //nivel de risco (0, 1 ou 2)
} Summary;

#endif
