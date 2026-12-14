#ifndef RETROSPECTIVA_H
#define RETROSPECTIVA_H

#define MAX_TAM 100000

typedef struct retrospectiva_ RETROSPECTIVA;

RETROSPECTIVA *retrospectiva_criar(void);
void retrospectiva_apagar(RETROSPECTIVA **r);
/* Devolve 0 se faltar memoria, ou 1 em caso de sucesso. */
int retrospectiva_ouve(RETROSPECTIVA *r, int u, int m);
int retrospectiva_quantas(RETROSPECTIVA *r, int u, int m);
int retrospectiva_posicao(RETROSPECTIVA *r, int m);
int retrospectiva_kesima(RETROSPECTIVA *r, int k);
int retrospectiva_favorita(RETROSPECTIVA *r, int u);
void retrospectiva_esquece(RETROSPECTIVA *r, int u);
void retrospectiva_impulso(RETROSPECTIVA *r, int x);
void retrospectiva_retira(RETROSPECTIVA *r, int m);
int retrospectiva_faixa(RETROSPECTIVA *r, int a, int b);

#endif
