all: polinomios gerador

polinomios: main.c polinomio.c polinomio.h
	gcc -std=c11 -Wall -Wextra -O2 -o polinomios main.c polinomio.c

gerador: gerador.c
	gcc -std=c11 -Wall -Wextra -O2 -o gerador gerador.c

run: polinomios
	./polinomios

clean:
	rm -f polinomios gerador
