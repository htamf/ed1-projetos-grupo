#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Gera as rajadas de comandos da secao 7 do enunciado.
   Le da entrada padrao o nome da rajada e o numero de cartas n.
   Uso: echo "SOBE 50000" | ./gerador > entrada.txt */

int main(void) {
    char rajada[20];
    int n, m, i, op;

    if (scanf("%19s %d", rajada, &n) != 2)
        return 1;

    if (strcmp(rajada, "SOBE") != 0 && strcmp(rajada, "CARTA") != 0 &&
        strcmp(rajada, "POSICAO") != 0 && strcmp(rajada, "CORTA") != 0 &&
        strcmp(rajada, "DESFAZ") != 0) {
        printf("rajada invalida: use SOBE, CARTA, POSICAO, CORTA ou DESFAZ\n");
        return 1;
    }

    srand(2026); /* semente fixa: a entrada sai sempre igual */

    m = 2 * n; /* a rajada tem m = 2n comandos */

    printf("BARALHO %d\n", n);
    /* x e p saem de 1 a n (no Linux o RAND_MAX e bem maior que 100000) */
    for (i = 0; i < m; i++) {
        if (strcmp(rajada, "SOBE") == 0) {
            printf("SOBE %d\n", rand() % n + 1);
        } else if (strcmp(rajada, "CARTA") == 0) {
            printf("CARTA %d\n", rand() % n + 1);
        } else if (strcmp(rajada, "POSICAO") == 0) {
            printf("POSICAO %d\n", rand() % n + 1);
        } else if (strcmp(rajada, "CORTA") == 0) {
            /* cada comando e CORTA x ou VIRA, com a mesma chance */
            if (rand() % 2 == 0)
                printf("CORTA %d\n", rand() % n + 1);
            else
                printf("VIRA\n");
        } else {
            /* rajada DESFAZ: trincas com duas operacoes sorteadas entre
               CORTA x, VIRA e SOBE x, e depois um DESFAZ; se m nao for
               multiplo de 3, a ultima trinca fica incompleta */
            if (i % 3 == 2) {
                printf("DESFAZ\n");
            } else {
                op = rand() % 3;
                if (op == 0)
                    printf("CORTA %d\n", rand() % n + 1);
                else if (op == 1)
                    printf("VIRA\n");
                else
                    printf("SOBE %d\n", rand() % n + 1);
            }
        }
    }
    printf("FIM\n");

    return 0;
}
