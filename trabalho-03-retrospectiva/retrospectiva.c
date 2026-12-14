#include <stdlib.h>
#include "retrospectiva.h"

typedef struct celula_ CELULA;
typedef struct no_avl_ NO_AVL;

struct celula_ {
    int usuario, musica, quantidade;
    CELULA *prox_linha, *ant_linha;
    CELULA *prox_coluna, *ant_coluna;
};

struct no_avl_ {
    int musica, total, altura, tamanho;
    NO_AVL *esquerda, *direita;
    CELULA *coluna;
};

struct retrospectiva_ {
    NO_AVL *raiz;
    CELULA *vetor_usuarios[MAX_TAM + 1];
    NO_AVL *vetor_musicas[MAX_TAM + 1];
};

static int altura(NO_AVL *no) {
    return no == NULL ? 0 : no->altura;
}

static int tamanho(NO_AVL *no) {
    return no == NULL ? 0 : no->tamanho;
}

/* Atualiza os dois campos que dependem dos filhos. */
static void atualizar(NO_AVL *no) {
    int a = altura(no->esquerda), b = altura(no->direita);
    no->altura = 1 + (a > b ? a : b);
    no->tamanho = 1 + tamanho(no->esquerda) + tamanho(no->direita);
}

static NO_AVL *rotacao_direita(NO_AVL *no) {
    NO_AVL *filho = no->esquerda;
    no->esquerda = filho->direita;
    filho->direita = no;
    atualizar(no);
    atualizar(filho);
    return filho;
}

static NO_AVL *rotacao_esquerda(NO_AVL *no) {
    NO_AVL *filho = no->direita;
    no->direita = filho->esquerda;
    filho->esquerda = no;
    atualizar(no);
    atualizar(filho);
    return filho;
}

static NO_AVL *balancear(NO_AVL *no) {
    int fator;
    if (no == NULL) return NULL;
    atualizar(no);
    fator = altura(no->esquerda) - altura(no->direita);
    if (fator > 1) {
        if (altura(no->esquerda->esquerda) < altura(no->esquerda->direita))
            no->esquerda = rotacao_esquerda(no->esquerda);
        return rotacao_direita(no);
    }
    if (fator < -1) {
        if (altura(no->direita->direita) < altura(no->direita->esquerda))
            no->direita = rotacao_direita(no->direita);
        return rotacao_esquerda(no);
    }
    return no;
}

/* Quem vem antes no ranking fica a esquerda. */
static int antes(NO_AVL *a, NO_AVL *b) {
    return a->total > b->total ||
           (a->total == b->total && a->musica < b->musica);
}

static NO_AVL *inserir(NO_AVL *raiz, NO_AVL *no) {
    if (raiz == NULL) return no;
    if (antes(no, raiz)) raiz->esquerda = inserir(raiz->esquerda, no);
    else raiz->direita = inserir(raiz->direita, no);
    return balancear(raiz);
}

/* Destaca o primeiro no sem copia de dados: o vetor continua valido. */
static NO_AVL *destacar_primeiro(NO_AVL *raiz, NO_AVL **primeiro) {
    if (raiz->esquerda == NULL) {
        *primeiro = raiz;
        return raiz->direita;
    }
    raiz->esquerda = destacar_primeiro(raiz->esquerda, primeiro);
    return balancear(raiz);
}

/* Retira o no da arvore, mas nao libera sua memoria. */
static NO_AVL *remover(NO_AVL *raiz, NO_AVL *no) {
    NO_AVL *substituto, *direita;
    if (raiz == NULL) return NULL;
    if (raiz == no) {
        if (raiz->esquerda == NULL) return raiz->direita;
        if (raiz->direita == NULL) return raiz->esquerda;
        direita = destacar_primeiro(raiz->direita, &substituto);
        substituto->esquerda = raiz->esquerda;
        substituto->direita = direita;
        return balancear(substituto);
    }
    if (antes(no, raiz)) raiz->esquerda = remover(raiz->esquerda, no);
    else raiz->direita = remover(raiz->direita, no);
    return balancear(raiz);
}

/* A chave so muda depois de retirar o no da AVL. */
static void alterar_total(RETROSPECTIVA *r, NO_AVL *no, int diferenca) {
    r->raiz = remover(r->raiz, no);
    no->total += diferenca;
    if (no->total == 0) {
        r->vetor_musicas[no->musica] = NULL;
        free(no);
    } else {
        no->esquerda = NULL;
        no->direita = NULL;
        no->altura = 1;
        no->tamanho = 1;
        r->raiz = inserir(r->raiz, no);
    }
}

static CELULA *buscar(RETROSPECTIVA *r, int u, int m) {
    CELULA *p = r->vetor_usuarios[u];
    while (p != NULL && p->musica != m) p = p->prox_linha;
    return p;
}

/* Desliga uma celula nas duas direcoes antes de libera-la. */
static void desligar(RETROSPECTIVA *r, CELULA *p) {
    NO_AVL *no = r->vetor_musicas[p->musica];
    if (p->ant_linha != NULL) p->ant_linha->prox_linha = p->prox_linha;
    else r->vetor_usuarios[p->usuario] = p->prox_linha;
    if (p->prox_linha != NULL) p->prox_linha->ant_linha = p->ant_linha;
    if (p->ant_coluna != NULL) p->ant_coluna->prox_coluna = p->prox_coluna;
    else no->coluna = p->prox_coluna;
    if (p->prox_coluna != NULL) p->prox_coluna->ant_coluna = p->ant_coluna;
    free(p);
}

RETROSPECTIVA *retrospectiva_criar(void) {
    RETROSPECTIVA *r = malloc(sizeof(RETROSPECTIVA));
    int i;
    if (r == NULL) return NULL;
    r->raiz = NULL;
    for (i = 0; i <= MAX_TAM; i++) {
        r->vetor_usuarios[i] = NULL;
        r->vetor_musicas[i] = NULL;
    }
    return r;
}

int retrospectiva_ouve(RETROSPECTIVA *r, int u, int m) {
    CELULA *p = buscar(r, u, m), *nova = NULL;
    NO_AVL *no = r->vetor_musicas[m];
    /* Reserva antes de mudar as estruturas; uma falha nao deixa metade pronta. */
    if (p == NULL) {
        nova = malloc(sizeof(CELULA));
        if (nova == NULL) return 0;
    }
    if (no == NULL) {
        no = malloc(sizeof(NO_AVL));
        if (no == NULL) {
            free(nova);
            return 0;
        }
        no->musica = m;
        no->total = 1;
        no->altura = 1;
        no->tamanho = 1;
        no->esquerda = NULL;
        no->direita = NULL;
        no->coluna = NULL;
        r->vetor_musicas[m] = no;
        r->raiz = inserir(r->raiz, no);
    } else alterar_total(r, no, 1);
    if (p != NULL) p->quantidade++;
    else {
        p = nova;
        p->usuario = u;
        p->musica = m;
        p->quantidade = 1;
        p->ant_linha = NULL;
        p->prox_linha = r->vetor_usuarios[u];
        if (p->prox_linha != NULL) p->prox_linha->ant_linha = p;
        r->vetor_usuarios[u] = p;
        p->ant_coluna = NULL;
        p->prox_coluna = no->coluna;
        if (p->prox_coluna != NULL) p->prox_coluna->ant_coluna = p;
        no->coluna = p;
    }
    return 1;
}

int retrospectiva_quantas(RETROSPECTIVA *r, int u, int m) {
    CELULA *p = buscar(r, u, m);
    return p == NULL ? 0 : p->quantidade;
}

int retrospectiva_posicao(RETROSPECTIVA *r, int m) {
    NO_AVL *no = r->vetor_musicas[m], *p = r->raiz;
    int posicao = 1;
    if (no == NULL) return -1;
    while (p != NULL) {
        if (p == no) return posicao + tamanho(p->esquerda);
        if (antes(no, p)) p = p->esquerda;
        else {
            posicao += tamanho(p->esquerda) + 1;
            p = p->direita;
        }
    }
    return -1;
}

int retrospectiva_kesima(RETROSPECTIVA *r, int k) {
    NO_AVL *p = r->raiz;
    int esquerda;
    if (k < 1 || k > tamanho(p)) return -1;
    while (p != NULL) {
        esquerda = tamanho(p->esquerda);
        if (k == esquerda + 1) return p->musica;
        if (k <= esquerda) p = p->esquerda;
        else {
            k -= esquerda + 1;
            p = p->direita;
        }
    }
    return -1;
}

int retrospectiva_favorita(RETROSPECTIVA *r, int u) {
    CELULA *p = r->vetor_usuarios[u];
    int favorita = -1, maior = 0;
    /* A linha inteira e percorrida em toda consulta. */
    while (p != NULL) {
        if (p->quantidade > maior ||
            (p->quantidade == maior && p->musica < favorita)) {
            maior = p->quantidade;
            favorita = p->musica;
        }
        p = p->prox_linha;
    }
    return favorita;
}

void retrospectiva_esquece(RETROSPECTIVA *r, int u) {
    CELULA *p;
    NO_AVL *no;
    int quantidade;
    while (r->vetor_usuarios[u] != NULL) {
        p = r->vetor_usuarios[u];
        no = r->vetor_musicas[p->musica];
        quantidade = p->quantidade;
        desligar(r, p);
        alterar_total(r, no, -quantidade);
    }
}

static void somar_impulso(NO_AVL *no, int x) {
    if (no == NULL) return;
    somar_impulso(no->esquerda, x);
    no->total += x;
    somar_impulso(no->direita, x);
}

void retrospectiva_impulso(RETROSPECTIVA *r, int x) {
    /* Todos recebem o mesmo valor: a ordem relativa nao muda. */
    somar_impulso(r->raiz, x);
}

void retrospectiva_retira(RETROSPECTIVA *r, int m) {
    NO_AVL *no = r->vetor_musicas[m];
    if (no == NULL) return;
    while (no->coluna != NULL) desligar(r, no->coluna);
    r->raiz = remover(r->raiz, no);
    r->vetor_musicas[m] = NULL;
    free(no);
}

/* Conta os totais >= limite aproveitando subarvores inteiras. */
static int contar_maiores_iguais(NO_AVL *no, int limite) {
    int quantidade = 0;
    while (no != NULL) {
        if (no->total >= limite) {
            quantidade += tamanho(no->esquerda) + 1;
            no = no->direita;
        } else no = no->esquerda;
    }
    return quantidade;
}

/* Versao estrita, sem precisar calcular b + 1. */
static int contar_maiores(NO_AVL *no, int limite) {
    int quantidade = 0;
    while (no != NULL) {
        if (no->total > limite) {
            quantidade += tamanho(no->esquerda) + 1;
            no = no->direita;
        } else no = no->esquerda;
    }
    return quantidade;
}

int retrospectiva_faixa(RETROSPECTIVA *r, int a, int b) {
    return contar_maiores_iguais(r->raiz, a) - contar_maiores(r->raiz, b);
}

static void apagar_arvore(NO_AVL *no) {
    if (no == NULL) return;
    apagar_arvore(no->esquerda);
    apagar_arvore(no->direita);
    free(no);
}

void retrospectiva_apagar(RETROSPECTIVA **r) {
    int u;
    CELULA *p, *proximo;
    if (r == NULL || *r == NULL) return;
    /* Cada celula e liberada uma vez, apenas pelas linhas. */
    for (u = 1; u <= MAX_TAM; u++) {
        p = (*r)->vetor_usuarios[u];
        while (p != NULL) {
            proximo = p->prox_linha;
            free(p);
            p = proximo;
        }
    }
    apagar_arvore((*r)->raiz);
    free(*r);
    *r = NULL;
}
