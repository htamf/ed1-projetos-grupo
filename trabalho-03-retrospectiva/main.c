#include "main.h"

/* Somente consultas escrevem na saida padrao. */
static void imprimir(int resposta) {
    if (resposta == -1) printf("-\n");
    else printf("%d\n", resposta);
}

int main(void) {
    RETROSPECTIVA *r = retrospectiva_criar();
    char comando[TAM_COMANDO];
    int a, b, resultado = 0;
    if (r == NULL) return 1;
    while (scanf("%19s", comando) == 1) {
        if (strcmp(comando, "FIM") == 0) break;
        if (strcmp(comando, "OUVE") == 0) {
            if (scanf("%d %d", &a, &b) == 2) {
                if (!retrospectiva_ouve(r, a, b)) {
                    resultado = 1;
                    break;
                }
            }
        } else if (strcmp(comando, "QUANTAS") == 0) {
            if (scanf("%d %d", &a, &b) == 2) imprimir(retrospectiva_quantas(r, a, b));
        } else if (strcmp(comando, "POSICAO") == 0) {
            if (scanf("%d", &a) == 1) imprimir(retrospectiva_posicao(r, a));
        } else if (strcmp(comando, "KESIMA") == 0) {
            if (scanf("%d", &a) == 1) imprimir(retrospectiva_kesima(r, a));
        } else if (strcmp(comando, "FAVORITA") == 0) {
            if (scanf("%d", &a) == 1) imprimir(retrospectiva_favorita(r, a));
        } else if (strcmp(comando, "ESQUECE") == 0) {
            if (scanf("%d", &a) == 1) retrospectiva_esquece(r, a);
        } else if (strcmp(comando, "IMPULSO") == 0) {
            if (scanf("%d", &a) == 1) retrospectiva_impulso(r, a);
        } else if (strcmp(comando, "RETIRA") == 0) {
            if (scanf("%d", &a) == 1) retrospectiva_retira(r, a);
        } else if (strcmp(comando, "FAIXA") == 0) {
            if (scanf("%d %d", &a, &b) == 2) imprimir(retrospectiva_faixa(r, a, b));
        }
    }
    retrospectiva_apagar(&r);
    return resultado;
}
