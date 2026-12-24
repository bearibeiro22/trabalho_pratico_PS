CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=gnu99 -Iinclude -Idocentes
HEADERS = $(wildcard include/*.h docentes/*.h)

all: analyze report gen_wearables

analyze: src/analyze.o src/stats.o src/parallel.o src/io.o docentes/generate_samples.o
	$(CC) $(CFLAGS) -o $@ $^

report: src/report.o src/aggregate.o src/io.o docentes/generate_summary.o
	$(CC) $(CFLAGS) -o $@ $^

gen_wearables: docentes/gen_wearables.o docentes/generate_samples.o
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f src/*.o docentes/*.o analyze report gen_wearables

.PHONY: all clean
