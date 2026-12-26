#include <assert.h>
#include <stdio.h>
#include "aggregate.h"

int main(void) {
    // id, amostras, min, max, media, passos, taqui, bradi, alertas, risco
    Summary v[] = {
        {1, 100, 50, 90, 60, 500, 0, 0,  3, 0},
        {2, 300, 50, 90, 80, 900, 0, 0,  9, 0},
        {3, 100, 50, 90, 70, 900, 0, 0,  9, 0},
        {4, 100, 50, 90, 70, 100, 0, 0, 30, 2},
        {5, 100, 50, 90, 70, 100, 0, 0,  1, 0},
        {6, 100, 50, 90, 70, 100, 0, 0, 10, 1},
    };
    int esperado[] = {4, 6, 2, 3, 1};
    Report r;

    aggregate(v, 6, &r);
    assert(r.risk[0] == 4 && r.risk[1] == 1 && r.risk[2] == 1);
    assert(r.active_id == 2);           // empate 2/3: menor id
    assert(r.steps_total == 2600);
    assert(r.hr_avg > 72.4 && r.hr_avg < 72.6);
    assert(r.n_top == 5);
    for (int i = 0; i < 5; i++)
        assert(r.top[i].participant_id == esperado[i]);

    aggregate(v, 2, &r);                // menos de 5 participantes
    assert(r.n_top == 2);

    printf("OK     aggregate\n");
    return 0;
}
