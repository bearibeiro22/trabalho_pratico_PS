#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "aggregate.h"

// 1 se a deve ficar à frente de b no top (mais alertas; empate: menor id)
static int more_alerts(const Summary *a, const Summary *b) {
    if (a->n_alert != b->n_alert)
        return a->n_alert > b->n_alert;
    return a->participant_id < b->participant_id;
}

// insere s no top 5, mantendo-o ordenado
static void top_insert(Report *r, const Summary *s) {
    int i = r->n_top;

    if (i == 5) {
        if (!more_alerts(s, &r->top[4]))
            return;
        i = 4;
    } else {
        r->n_top++;
    }
    while (i > 0 && more_alerts(s, &r->top[i - 1])) {
        r->top[i] = r->top[i - 1];
        i--;
    }
    r->top[i] = *s;
}

void aggregate(const Summary *v, int n, Report *r) {
    long long hr_sum = 0, total_samples = 0;

    memset(r, 0, sizeof(*r));
    r->participants = n;

    for (int i = 0; i < n; i++) {
        const Summary *s = &v[i];

        if (s->risk >= 0 && s->risk <= 2)
            r->risk[s->risk]++;

        hr_sum += (long long)s->hr_avg * s->n_samples;
        total_samples += s->n_samples;
        r->steps_total += s->steps_total;

        if (r->active_id == 0 || s->steps_total > r->active_steps ||
            (s->steps_total == r->active_steps && s->participant_id < r->active_id)) {
            r->active_id = s->participant_id;
            r->active_steps = s->steps_total;
        }
        top_insert(r, s);
    }

    if (total_samples > 0)
        r->hr_avg = (double)hr_sum / total_samples;
}

int report_write(int fd, const Report *r) {
    char buf[2048];
    int len = snprintf(buf, sizeof(buf),
        "Total de Participantes: %d\n"
        "Participantes com risco BAIXO: %d\n"
        "Participantes com risco MEDIO: %d\n"
        "Participantes com risco ALTO: %d\n"
        "Frequencia cardiaca media global: %.1f bpm\n"
        "Total de passos: %ld\n"
        "Participante mais ativo: %d (%d passos)\n"
        "Top %d participantes com mais alertas:\n",
        r->participants, r->risk[0], r->risk[1], r->risk[2], r->hr_avg,
        r->steps_total, r->active_id, r->active_steps, r->n_top);

    for (int i = 0; i < r->n_top; i++)
        len += snprintf(buf + len, sizeof(buf) - len,
                        "%d. Participante %d: %d amostras de alerta\n",
                        i + 1, r->top[i].participant_id, r->top[i].n_alert);

    // o write pode escrever menos do que o pedido
    for (int done = 0; done < len; ) {
        ssize_t w = write(fd, buf + done, len - done);
        if (w < 0) {
            perror("write");
            return -1;
        }
        done += w;
    }
    return 0;
}
