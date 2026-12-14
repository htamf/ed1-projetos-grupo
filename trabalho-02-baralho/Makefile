# Compila o programa principal (main) e o gerador em executaveis separados
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2

all: main gerador

main: main.o baralho.o
	$(CC) $(CFLAGS) -o main main.o baralho.o

main.o: main.c main.h baralho.h
	$(CC) $(CFLAGS) -c main.c

baralho.o: baralho.c baralho.h
	$(CC) $(CFLAGS) -c baralho.c

gerador: gerador.c
	$(CC) $(CFLAGS) -o gerador gerador.c

run: main
	./main

clean:
	rm -f *.o main gerador
