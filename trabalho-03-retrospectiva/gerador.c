#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Sorteio por rejeicao: evita favorecer restos de rand() % limite.
   Junta dois sorteios para cobrir 100000 mesmo com RAND_MAX = 32767. */
static int sortear(int limite) {
    unsigned long long base = (unsigned long long) RAND_MAX + 1;
    unsigned long long faixa = base * base, valor, corte;
    corte = faixa - faixa % limite;
    do {
        valor = (unsigned long long) rand() * base;
        valor += rand();
    } while (valor >= corte);
    return (int) (valor % limite) + 1;
}

/* Uso: echo "POSICAO 50000" | ./gerador > entrada.txt */
int main(void) {
    char rajada[20];
    int n, i, u, m;
    if (scanf("%19s %d", rajada, &n) != 2) return 1;
    if (n < 1 || n > 100000) return 1;
    if (strcmp(rajada, "POSICAO") != 0 && strcmp(rajada, "KESIMA") != 0 &&
        strcmp(rajada, "FAVORITA") != 0 && strcmp(rajada, "IMPULSO") != 0 &&
        strcmp(rajada, "RETIRA") != 0) return 1;
    srand(2026);
    for (i = 0; i < n; i++) {
        u = sortear(n);
        m = sortear(n);
        printf("OUVE %d %d\n", u, m);
    }
    for (i = 0; i < n; i++) {
        if (strcmp(rajada, "POSICAO") == 0) printf("POSICAO %d\n", sortear(n));
        else if (strcmp(rajada, "KESIMA") == 0) printf("KESIMA %d\n", sortear(n));
        else if (strcmp(rajada, "FAVORITA") == 0) printf("FAVORITA %d\n", sortear(n));
        else if (strcmp(rajada, "IMPULSO") == 0) {
            if (i % 2 == 0) printf("IMPULSO %d\n", sortear(1000));
            else printf("KESIMA %d\n", sortear(n));
        } else {
            if (i % 2 == 0) printf("RETIRA %d\n", sortear(n));
            else printf("FAVORITA %d\n", sortear(n));
        }
    }
    printf("FIM\n");
    return 0;
}
