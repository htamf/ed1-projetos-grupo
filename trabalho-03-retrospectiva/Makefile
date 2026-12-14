CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2

.PHONY: all run clean
all: main gerador

main: main.o retrospectiva.o
	$(CC) $(CFLAGS) -o main main.o retrospectiva.o

main.o: main.c main.h retrospectiva.h
	$(CC) $(CFLAGS) -c main.c

retrospectiva.o: retrospectiva.c retrospectiva.h
	$(CC) $(CFLAGS) -c retrospectiva.c

gerador: gerador.c
	$(CC) $(CFLAGS) -o gerador gerador.c

run: main
	./main

clean:
	rm -f *.o main gerador
