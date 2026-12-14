#include <stdio.h>
#include <stdlib.h>
#include "polinomio.h"

typedef struct no_ NO;

struct no_ {
    long long coef;
    long long grau;
    NO *proximo;
};

struct polinomio_ {
    NO *inicio;     /* termo de maior grau */
    int tamanho;    /* quantidade de termos */
};

/* Cria um polinomio nulo (lista vazia) */
POLINOMIO *polinomio_criar(void) {
    POLINOMIO *p = (POLINOMIO *) malloc(sizeof(POLINOMIO));
    if (p != NULL) {
        p->inicio = NULL;
        p->tamanho = 0;
    }
    return p;
}

/* Libera todos os nos, mas mantem o polinomio (ele vira nulo) */
static void apagar_nos(POLINOMIO *p) {
    NO *atual = p->inicio;
    NO *aux;

    while (atual != NULL) {
        aux = atual;
        atual = atual->proximo;
        free(aux);
    }
    p->inicio = NULL;
    p->tamanho = 0;
}

/* Apaga o polinomio inteiro */
void polinomio_apagar(POLINOMIO **p) {
    if (*p == NULL)
        return;
    apagar_nos(*p);
    free(*p);
    *p = NULL;
}

/* Soma o termo coef*x^grau ao polinomio, mantendo a ordem decrescente.
   Se o grau ja existe os coeficientes sao somados, e se a soma der zero
   o termo e removido. Usada pelo DEF e pelo ADD. */
boolean polinomio_adicionar(POLINOMIO *p, long long coef, long long grau) {
    NO *atual, *anterior, *pnovo;

    if (p == NULL)
        return FALSE;
    if (coef == 0)
        return TRUE; /* nada acontece */

    /* procura o primeiro no com grau menor ou igual ao grau novo */
    anterior = NULL;
    atual = p->inicio;
    while (atual != NULL && atual->grau > grau) {
        anterior = atual;
        atual = atual->proximo;
    }

    /* o grau ja existe */
    if (atual != NULL && atual->grau == grau) {
        atual->coef = atual->coef + coef;
        if (atual->coef == 0) {
            if (anterior == NULL)
                p->inicio = atual->proximo;
            else
                anterior->proximo = atual->proximo;
            free(atual);
            p->tamanho--;
        }
        return TRUE;
    }

    /* o grau nao existe: cria um no entre anterior e atual */
    pnovo = (NO *) malloc(sizeof(NO));
    if (pnovo == NULL)
        return FALSE;
    pnovo->coef = coef;
    pnovo->grau = grau;
    pnovo->proximo = atual;
    if (anterior == NULL)
        p->inicio = pnovo;
    else
        anterior->proximo = pnovo;
    p->tamanho++;
    return TRUE;
}

/* Coloca um termo no final da lista. So pode ser usada quando o grau e
   menor que todos os que ja estao nela. "ultimo" guarda o ultimo no. */
static void inserir_fim(POLINOMIO *p, NO **ultimo, long long coef, long long grau) {
    NO *pnovo = (NO *) malloc(sizeof(NO));
    if (pnovo == NULL)
        return;
    pnovo->coef = coef;
    pnovo->grau = grau;
    pnovo->proximo = NULL;

    if (*ultimo == NULL)
        p->inicio = pnovo;
    else
        (*ultimo)->proximo = pnovo;
    *ultimo = pnovo;
    p->tamanho++;
}

/* Retorna um polinomio novo com a + b.
   As duas listas estao em ordem decrescente, entao percorremos as duas ao
   mesmo tempo, sempre pegando o termo de maior grau (como juntar duas
   listas ordenadas). */
POLINOMIO *polinomio_soma(POLINOMIO *a, POLINOMIO *b) {
    POLINOMIO *r = polinomio_criar();
    NO *pa = a->inicio;
    NO *pb = b->inicio;
    NO *ultimo = NULL;

    if (r == NULL)
        return NULL;

    while (pa != NULL && pb != NULL) {
        if (pa->grau > pb->grau) {
            inserir_fim(r, &ultimo, pa->coef, pa->grau);
            pa = pa->proximo;
        } else if (pb->grau > pa->grau) {
            inserir_fim(r, &ultimo, pb->coef, pb->grau);
            pb = pb->proximo;
        } else {
            /* mesmo grau: soma, e so guarda se nao zerar */
            if (pa->coef + pb->coef != 0)
                inserir_fim(r, &ultimo, pa->coef + pb->coef, pa->grau);
            pa = pa->proximo;
            pb = pb->proximo;
        }
    }

    /* copia o que sobrou de uma das listas */
    while (pa != NULL) {
        inserir_fim(r, &ultimo, pa->coef, pa->grau);
        pa = pa->proximo;
    }
    while (pb != NULL) {
        inserir_fim(r, &ultimo, pb->coef, pb->grau);
        pb = pb->proximo;
    }
    return r;
}

/* Retorna um polinomio novo com a * b.
   Para cada termo de a, multiplica esse termo por b inteiro (o resultado
   parcial ja sai em ordem decrescente, porque todos os graus de b sao
   somados ao mesmo valor) e soma o parcial no resultado. */
POLINOMIO *polinomio_produto(POLINOMIO *a, POLINOMIO *b) {
    POLINOMIO *r = polinomio_criar();
    POLINOMIO *parcial, *nova_soma, *troca;
    NO *pa, *pb, *ultimo;

    /* a * b = b * a. Cada volta do laco de fora faz uma soma com o
       resultado, entao e melhor que o laco de fora seja o menor polinomio */
    if (a->tamanho > b->tamanho) {
        troca = a;
        a = b;
        b = troca;
    }

    for (pa = a->inicio; pa != NULL; pa = pa->proximo) {
        parcial = polinomio_criar();
        ultimo = NULL;
        for (pb = b->inicio; pb != NULL; pb = pb->proximo)
            inserir_fim(parcial, &ultimo, pa->coef * pb->coef, pa->grau + pb->grau);

        nova_soma = polinomio_soma(r, parcial);
        polinomio_apagar(&r);
        polinomio_apagar(&parcial);
        r = nova_soma;
    }
    return r;
}

/* Multiplica todos os coeficientes por c */
void polinomio_escala(POLINOMIO *p, long long c) {
    NO *atual;

    if (c == 0) {
        apagar_nos(p); /* polinomio vira nulo */
        return;
    }
    for (atual = p->inicio; atual != NULL; atual = atual->proximo)
        atual->coef = atual->coef * c;
}

/* Coeficiente do termo de grau "grau" (0 se nao existir) */
long long polinomio_coef(POLINOMIO *p, long long grau) {
    NO *atual = p->inicio;

    /* como a lista e decrescente, podemos parar quando passar do grau */
    while (atual != NULL && atual->grau > grau)
        atual = atual->proximo;

    if (atual != NULL && atual->grau == grau)
        return atual->coef;
    return 0;
}

/* Remove o termo de grau "grau", se existir */
void polinomio_remover(POLINOMIO *p, long long grau) {
    NO *atual = p->inicio;
    NO *aux = NULL; /* no anterior ao atual */

    while (atual != NULL && atual->grau > grau) {
        aux = atual;
        atual = atual->proximo;
    }

    if (atual != NULL && atual->grau == grau) {
        if (atual == p->inicio)
            p->inicio = atual->proximo;
        else
            aux->proximo = atual->proximo;
        free(atual);
        p->tamanho--;
    }
}

/* Remove o termo de menor grau, que e o ultimo no da lista */
void polinomio_remover_menor(POLINOMIO *p) {
    NO *atual = p->inicio;
    NO *aux = NULL;

    if (atual == NULL)
        return; /* polinomio nulo: nada acontece */

    while (atual->proximo != NULL) {
        aux = atual;
        atual = atual->proximo;
    }

    if (aux == NULL)
        p->inicio = NULL; /* tinha um termo so */
    else
        aux->proximo = NULL;
    free(atual);
    p->tamanho--;
}

/* Maior grau: e o primeiro no. -1 para o polinomio nulo */
long long polinomio_grau(POLINOMIO *p) {
    if (p->inicio == NULL)
        return -1;
    return p->inicio->grau;
}

/* Imprime em ordem decrescente de grau */
void polinomio_imprimir(POLINOMIO *p) {
    NO *atual = p->inicio;

    if (atual == NULL) {
        printf("0\n");
        return;
    }
    printf("%lld*x^%lld", atual->coef, atual->grau);
    for (atual = atual->proximo; atual != NULL; atual = atual->proximo)
        printf(" %lld*x^%lld", atual->coef, atual->grau);
    printf("\n");
}

/* Imprime em ordem crescente de grau.
   A lista so anda para frente, entao guardamos os enderecos dos nos num
   vetor auxiliar e imprimimos o vetor de tras para frente. Nao usamos
   recursao porque com muitos termos a pilha de chamadas pode estourar. */
void polinomio_imprimir_inv(POLINOMIO *p) {
    NO **vetor;
    NO *atual;
    int i, n;

    if (p->inicio == NULL) {
        printf("0\n");
        return;
    }

    vetor = (NO **) malloc(p->tamanho * sizeof(NO *));
    if (vetor == NULL)
        return;

    n = 0;
    for (atual = p->inicio; atual != NULL; atual = atual->proximo) {
        vetor[n] = atual;
        n++;
    }

    printf("%lld*x^%lld", vetor[n - 1]->coef, vetor[n - 1]->grau);
    for (i = n - 2; i >= 0; i--)
        printf(" %lld*x^%lld", vetor[i]->coef, vetor[i]->grau);
    printf("\n");

    free(vetor);
}
