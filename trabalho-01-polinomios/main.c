#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "polinomio.h"

#define MAX_POLINOMIOS 512
#define TAM_NOME 33 /* 32 caracteres + '\0' */

/* Tabela que liga cada nome ao seu polinomio */
typedef struct {
    char nome[TAM_NOME];
    POLINOMIO *pol; /* NULL indica posicao livre */
} ENTRADA;

ENTRADA tabela[MAX_POLINOMIOS];

/* Retorna a posicao do nome na tabela, ou -1 se nao existir */
int buscar(char *nome) {
    int i;
    for (i = 0; i < MAX_POLINOMIOS; i++) {
        if (tabela[i].pol != NULL && strcmp(tabela[i].nome, nome) == 0)
            return i;
    }
    return -1;
}

/* Retorna o polinomio com esse nome */
POLINOMIO *pegar(char *nome) {
    int i = buscar(nome);
    if (i == -1)
        return NULL;
    return tabela[i].pol;
}

/* Guarda p com esse nome. Se o nome ja existia, o conteudo antigo e apagado */
void guardar(char *nome, POLINOMIO *p) {
    int i = buscar(nome);

    if (i != -1) {
        polinomio_apagar(&tabela[i].pol);
        tabela[i].pol = p;
        return;
    }

    for (i = 0; i < MAX_POLINOMIOS; i++) {
        if (tabela[i].pol == NULL) {
            strcpy(tabela[i].nome, nome);
            tabela[i].pol = p;
            return;
        }
    }
}

/* LIBERA: apaga o polinomio e o nome fica livre */
void liberar(char *nome) {
    int i = buscar(nome);
    if (i != -1)
        polinomio_apagar(&tabela[i].pol);
}

int main(void) {
    char comando[20];
    char a[TAM_NOME], b[TAM_NOME], r[TAM_NOME];
    long long coef, grau;
    int k, i;
    POLINOMIO *novo;

    while (scanf("%19s", comando) == 1) {

        if (strcmp(comando, "FIM") == 0) {
            break;

        } else if (strcmp(comando, "DEF") == 0) {
            if (scanf("%32s %d", a, &k) != 2)
                break;
            novo = polinomio_criar();
            for (i = 0; i < k; i++) {
                if (scanf("%lld %lld", &coef, &grau) != 2)
                    break;
                polinomio_adicionar(novo, coef, grau);
            }
            guardar(a, novo);

        } else if (strcmp(comando, "SOMA") == 0) {
            if (scanf("%32s %32s %32s", a, b, r) != 3)
                break;
            /* calcula antes de guardar, porque R pode ser o proprio A ou B */
            novo = polinomio_soma(pegar(a), pegar(b));
            guardar(r, novo);

        } else if (strcmp(comando, "PROD") == 0) {
            if (scanf("%32s %32s %32s", a, b, r) != 3)
                break;
            novo = polinomio_produto(pegar(a), pegar(b));
            guardar(r, novo);

        } else if (strcmp(comando, "ADD") == 0) {
            if (scanf("%32s %lld %lld", a, &coef, &grau) != 3)
                break;
            polinomio_adicionar(pegar(a), coef, grau);

        } else if (strcmp(comando, "ESCALA") == 0) {
            if (scanf("%32s %lld", a, &coef) != 2)
                break;
            polinomio_escala(pegar(a), coef);

        } else if (strcmp(comando, "COEF") == 0) {
            if (scanf("%32s %lld", a, &grau) != 2)
                break;
            printf("%lld\n", polinomio_coef(pegar(a), grau));

        } else if (strcmp(comando, "REMOVE") == 0) {
            if (scanf("%32s %lld", a, &grau) != 2)
                break;
            polinomio_remover(pegar(a), grau);

        } else if (strcmp(comando, "REMOVEMENOR") == 0) {
            if (scanf("%32s", a) != 1)
                break;
            polinomio_remover_menor(pegar(a));

        } else if (strcmp(comando, "GRAU") == 0) {
            if (scanf("%32s", a) != 1)
                break;
            printf("%lld\n", polinomio_grau(pegar(a)));

        } else if (strcmp(comando, "IMPRIME") == 0) {
            if (scanf("%32s", a) != 1)
                break;
            polinomio_imprimir(pegar(a));

        } else if (strcmp(comando, "IMPRIMEINV") == 0) {
            if (scanf("%32s", a) != 1)
                break;
            polinomio_imprimir_inv(pegar(a));

        } else if (strcmp(comando, "LIBERA") == 0) {
            if (scanf("%32s", a) != 1)
                break;
            liberar(a);
        }
    }

    /* apaga os polinomios que sobraram */
    for (i = 0; i < MAX_POLINOMIOS; i++)
        polinomio_apagar(&tabela[i].pol);

    return 0;
}
