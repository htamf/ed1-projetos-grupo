#include "main.h"

/* Programa principal: le os comandos da entrada padrao ate o FIM
   e chama a funcao do TAD correspondente a cada um. */
int main(void) {
    BARALHO *b = NULL; /* o baralho atual (so existe um) */
    char comando[TAM_COMANDO]; /* nome do comando lido */
    int valor; /* argumento do comando: n, x, k ou p */

    while (scanf("%19s", comando) == 1) {
        if (strcmp(comando, "FIM") == 0) {
            break;
        }
        else if (strcmp(comando, "BARALHO") == 0) {
            if (scanf("%d", &valor) == 1) {
                baralho_apagar(&b); /* descarta o baralho anterior e o historico */
                b = baralho_criar(valor);
            }
        }
        else if (strcmp(comando, "CORTA") == 0) {
            if (scanf("%d", &valor) == 1) {
                baralho_corta(b, valor);
            }
        }
        else if (strcmp(comando, "SOBE") == 0) {
            if (scanf("%d", &valor) == 1) {
                baralho_sobe(b, valor);
            }
        }
        else if (strcmp(comando, "VIRA") == 0) {
            baralho_vira(b);
        }
        else if (strcmp(comando, "VIRATOPO") == 0) {
            if (scanf("%d", &valor) == 1) {
                baralho_viratopo(b, valor);
            }
        }
        else if (strcmp(comando, "DESFAZ") == 0) {
            baralho_desfaz(b);
        }
        else if (strcmp(comando, "CARTA") == 0) {
            if (scanf("%d", &valor) == 1) {
                printf("%d\n", baralho_carta(b, valor));
            }
        }
        else if (strcmp(comando, "POSICAO") == 0) {
            if (scanf("%d", &valor) == 1) {
                printf("%d\n", baralho_posicao(b, valor));
            }
        }
        else if (strcmp(comando, "MOSTRA") == 0) {
            baralho_mostra(b);
        }
    }

    baralho_apagar(&b); /* libera a memoria antes de sair */
    return 0;
}
