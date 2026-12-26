#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "aggregate.h"
#include "io.h"
#include "generate_summary.h"   // 1ª fase

static int usage(const char *prog) {
    fprintf(stderr, "uso: %s <num_participants>\n"
                    "     %s <num_participants> <output_file> [io_mode]\n",
            prog, prog);
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 4)
        return usage(argv[0]);

    char *end;
    long n = strtol(argv[1], &end, 10);
    if (end == argv[1] || *end != '\0' || n <= 0 || n > INT_MAX)
        return usage(argv[0]);

    int io_mode = IO_BASE;
    if (argc == 4) {
        if ((argv[3][0] != '0' && argv[3][0] != '1') || argv[3][1] != '\0')
            return usage(argv[0]);
        io_mode = argv[3][0] - '0';
    }

    Summary *v = malloc(n * sizeof(*v));
    if (v == NULL) {
        perror("malloc");
        return 1;
    }

    if (argc == 2) {
        // 1ª fase: summaries gerados pela função dos docentes
        for (int i = 0; i < n; i++)
            v[i] = generate_summary(i + 1);
    } else if (read_summaries(v, n, io_mode) < 0) {
        // 2ª fase: summaries guardados pelo analyze
        fprintf(stderr, "erro ao ler os summaries\n");
        free(v);
        return 1;
    }

    Report r;
    aggregate(v, n, &r);
    free(v);

    if (argc == 2)
        return report_write(STDOUT_FILENO, &r) < 0;

    int fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        return 1;
    }
    int err = report_write(fd, &r) < 0;
    if (close(fd) < 0) {
        perror("close");
        err = 1;
    }
    return err;
}
