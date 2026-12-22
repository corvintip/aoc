CC = gcc
CFLAGS = -Wall -Wextra
OUT = bin
LIB = lib
LIBSRC = $(LIB)/str.c $(LIB)/fs.c

.PHONY = all clean 2026 2026/day1 2026/day2 2026/day3 2026/day4 2026/day5

all: 2026

clean:
	rm -rf $(OUT)

2026: 2026/day1 2026/day2 2026/day3 2026/day4 2026/day5

2026/day1: $(OUT)/2026/day1/1/1 $(OUT)/2026/day1/2/2
2026/day2: $(OUT)/2026/day2/1/1 $(OUT)/2026/day2/2/2
2026/day3: $(OUT)/2026/day3/day3
2026/day4: $(OUT)/2026/day4/day4
2026/day5: $(OUT)/2026/day5/day5

$(OUT)/2026/%: 2026/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -I $(LIB) -o $@ $< $(LIBSRC)

