#include <stdio.h>
#include <stdlib.h>

/* Gera a entrada de teste da secao 7 do enunciado.
   Uso: ./gerador > entrada.txt */

#define TERMOS 50000
#define GRAU_MAX 500000
#define ESCALAS 20000

char usado[GRAU_MAX + 1]; /* usado[g] = 1 se o grau g ja foi sorteado */

/* Imprime um DEF com TERMOS termos de graus diferentes em [0, GRAU_MAX]
   e coeficientes em [-1000, 1000] */
void gerar_def(char *nome) {
    int i, grau;

    for (i = 0; i <= GRAU_MAX; i++)
        usado[i] = 0;

    printf("DEF %s %d\n", nome, TERMOS);
    for (i = 0; i < TERMOS; i++) {
        /* sorteia de novo ate achar um grau que ainda nao saiu
           (no Linux o RAND_MAX e bem maior que 500000) */
        do {
            grau = rand() % (GRAU_MAX + 1);
        } while (usado[grau]);
        usado[grau] = 1;

        printf("%d %d\n", rand() % 2001 - 1000, grau);
    }
}

int main(void) {
    int i;

    srand(2026); /* semente fixa: a entrada sai sempre igual */

    gerar_def("A");
    for (i = 0; i < ESCALAS; i++) {
        if (rand() % 2 == 0)
            printf("ESCALA A 1\n");
        else
            printf("ESCALA A -1\n");
    }
    printf("IMPRIME A\n");
    printf("GRAU A\n");
    gerar_def("B");
    printf("SOMA A B C\n");
    printf("FIM\n");

    return 0;
}
