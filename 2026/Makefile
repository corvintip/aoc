CC = gcc
CFLAGS = -Wall -Wextra

.PHONY = all day1 clean

all: day1

clean:
	rm day1/*.o

day1: day1/1.o day1/2.o

day1/%.o: day1/%.c
	$(CC) $(CFLAGS) -o $@ $<

