#ifndef BARALHO_H
#define BARALHO_H

/* baralho guardado em uma lista dinamica duplamente encadeada
circular com um vetor auxiliar indexado pelo rotulo da carta */
typedef struct baralho_ BARALHO;

/* cria o baralho com as cartas 1, 2, ..., n e o historico vazio */
BARALHO *baralho_criar(int n);
/* libera o baralho inteiro e deixa o ponteiro em NULL */
void baralho_apagar(BARALHO **b);

/* operacoes que alteram o baralho (entram no historico) */
void baralho_corta(BARALHO *b, int x);
void baralho_sobe(BARALHO *b, int x);
void baralho_vira(BARALHO *b);
void baralho_viratopo(BARALHO *b, int k);
/* desfaz a operacao mais recente do historico */
void baralho_desfaz(BARALHO *b);

/* consultas (nao entram no historico) */
int baralho_carta(BARALHO *b, int p);
int baralho_posicao(BARALHO *b, int x);
void baralho_mostra(BARALHO *b);

#endif