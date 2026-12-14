#ifndef POLINOMIO_H
#define POLINOMIO_H

#define TRUE 1
#define FALSE 0
#define boolean int

/* Polinomio esparso guardado em uma lista dinamica simplesmente
   encadeada, ordenada por grau decrescente */
typedef struct polinomio_ POLINOMIO;

POLINOMIO *polinomio_criar(void);
void polinomio_apagar(POLINOMIO **p);

boolean polinomio_adicionar(POLINOMIO *p, long long coef, long long grau);
POLINOMIO *polinomio_soma(POLINOMIO *a, POLINOMIO *b);
POLINOMIO *polinomio_produto(POLINOMIO *a, POLINOMIO *b);
void polinomio_escala(POLINOMIO *p, long long c);
long long polinomio_coef(POLINOMIO *p, long long grau);
void polinomio_remover(POLINOMIO *p, long long grau);
void polinomio_remover_menor(POLINOMIO *p);
long long polinomio_grau(POLINOMIO *p);
void polinomio_imprimir(POLINOMIO *p);
void polinomio_imprimir_inv(POLINOMIO *p);

#endif
