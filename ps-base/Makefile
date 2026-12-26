CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=gnu99 -Iinclude -Idocentes
HEADERS = $(wildcard include/*.h docentes/*.h)

all: analyze report gen_wearables

analyze: sourcecode/analyze.o sourcecode/stats.o sourcecode/parallel.o sourcecode/io.o docentes/generate_samples.o
	$(CC) $(CFLAGS) -o $@ $^

report: sourcecode/report.o sourcecode/aggregate.o sourcecode/io.o docentes/generate_summary.o
	$(CC) $(CFLAGS) -o $@ $^

gen_wearables: docentes/gen_wearables.o docentes/generate_samples.o
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f sourcecode/*.o docentes/*.o analyze report gen_wearables

.PHONY: all clean
