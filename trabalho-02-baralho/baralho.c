#include <stdio.h>
#include <stdlib.h>
#include "baralho.h"

#define LIMITE_HISTORICO 100 /* o historico guarda no maximo as 100 operacoes mais recentes */

#define OP_CORTA 0
#define OP_SOBE 1
#define OP_VIRA 2
#define OP_VIRATOPO 3

typedef struct no_ NO;

struct no_ {
    int rotulo;
    NO *proximo;
    NO *anterior;
};

/* um registro do historico guarda o necessario para desfazer */
typedef struct registro_ REGISTRO;

struct registro_ {
    int operacao; // definimos um inteiro para cada operacao
    NO *no; // necessario para CORTA e SOBE
    NO *antigo_inicio; // necessario para saber qual era o topo antes de SOBE
    NO *antecessor; // carta que estava logo acima de x, necessario para desfazer o SOBE
    int k; // para saber quantidade de cartas, necessario para VIRATOPO
};

struct baralho_ {
    NO *inicio; /* topo do baralho */
    int tamanho; /* quantidade de cartas */
    int invertido; /* indica se o baralho foi invertido (1) ou esta normal (0) */
    NO **vetor_rotulos; /* vetor que guarda o endereco das cartas por rotulo (indice) */
    REGISTRO historico[LIMITE_HISTORICO]; /* vetor que guarda as informacoes das ultimas operacoes */
    int primeiro; /* posicao do registro mais antigo */
    int quantidade; /* quantos registros estao guardados */

};

/* funcao que guarda um registro no fim do historico. se ja atingiu
o limite de registros, o mais antigo eh descartado. usada por CORTA,
SOBE, VIRA e VIRATOPO, antes de alterar o baralho. */
void historico_registrar(BARALHO *b, REGISTRO r) {
    int posicao;

    if (b->quantidade == LIMITE_HISTORICO) {
        b->primeiro = (b->primeiro + 1) % LIMITE_HISTORICO;
        b->quantidade--; // remove o primeiro elemento
    }
    // descobre onde o novo elemento entra
    posicao = (b->primeiro + b->quantidade) % LIMITE_HISTORICO;
    
    b->historico[posicao] = r;
    b->quantidade++;
    return ;
}

/* Retira a operacao mais recente do historico. */
int historico_retirar(BARALHO *b, REGISTRO *r) {
    int posicao; 

    if (b == NULL || r == NULL || b->quantidade == 0){ /* verifica se o baralho e o ponteiro r sao validos e se o historico nao esta vazio */
        return 0;
    }
    else{
        posicao = (b->primeiro + b->quantidade - 1) % LIMITE_HISTORICO; /* acha a posicao da operacao mais recente para remove-la*/

        *r = b->historico[posicao]; /* copia os dados da operacao encontrada para saber o que foi desfeito */
        b->quantidade--;
        return 1;
    }
}

/* Cria o baralho com as n cartas (1, 2, ..., n)*/
BARALHO *baralho_criar(int n) {
    BARALHO *b;
    NO *no, *ultimo = NULL;
    int i;

    //tratamento de erro
    if (n < 1) {
        return NULL;
    }

    //cria
    b = malloc(sizeof *b);

    //tratamento de erro
    if (b == NULL) {
        return NULL;
    }

    //aloca
    b->vetor_rotulos = malloc((n + 1) * sizeof(NO *));

    //tratamento de erro
    if (b->vetor_rotulos == NULL) {
        free(b);
        return NULL;
    }

    //inicializacao
    b->inicio = NULL;
    b->tamanho = n;
    b->invertido = 0;
    b->primeiro = 0;
    b->quantidade = 0;

    b->vetor_rotulos[0] = NULL;
    for (i = 1; i <= n; i++) {
        no = malloc(sizeof *no);

        //tratamento de erro
        if (no == NULL) {
            NO *atual = b->inicio;
            int j;

            for (j = 0; j < i - 1; j++) {
                NO *prox = atual->proximo;
                free(atual);
                atual = prox;
            }

            free(b->vetor_rotulos);
            free(b);
            return NULL; //aborta tudo se tiver dado erro
        }

        //preenchimento de nos e do vetor auxiliar
        no->rotulo = i;
        b->vetor_rotulos[i] = no;

        //insercao
        if (b->inicio == NULL) { //primeira carta
            b->inicio = no;
            no->proximo = no;
            no->anterior = no;
        } 
        else {//nao eh a primeira carta
            //organizacao dos ponteiros
            no->anterior = ultimo; 
            no->proximo = b->inicio;
            ultimo->proximo = no;
            b->inicio->anterior = no;
        }
        
        ultimo = no;
    }
    //baralho criado (o historico comeca vazio)
    return b;
}

/* apaga o baralho inteiro */
void baralho_apagar(BARALHO **b) {
    BARALHO *baralho;
    NO *atual;
    int i;

    if (b == NULL || *b == NULL) {
        return ;
    }

    baralho = *b;
    atual = baralho->inicio;

    for (i = 0; i < baralho->tamanho; i++) {
        NO *prox = atual->proximo;
        free(atual);
        atual = prox;
    }

    free(baralho->vetor_rotulos);
    free(baralho);

    *b = NULL;
    return ;
}

/* coloca a carta x no topo, girando o baralho */
void baralho_corta(BARALHO *b, int x) {
    REGISTRO r;

    if (b == NULL) {
        return ;
    }

    // preenche o registro 
    r.operacao = OP_CORTA;
    r.no = b->inicio;
    // campos que o corta nao usa sao limpos/zerados
    r.antigo_inicio = NULL;
    r.antecessor = NULL;
    r.k = 0;

    historico_registrar(b, r);
    
    b->inicio = b->vetor_rotulos[x];
    return ;
}

/* retira a carta x e coloca-a no topo */
void baralho_sobe(BARALHO *b, int x) {
    REGISTRO r;
    NO *no, *ant, *prox, *ultimo;

    if (b == NULL) {
        return ;
    }

    no = b->vetor_rotulos[x];

    r.operacao = OP_SOBE;
    r.no = no;
    r.antigo_inicio = b->inicio;
    r.k = 0;
    
    if (b->invertido) {
        r.antecessor = no->proximo;
    }
    else {
        r.antecessor = no->anterior;
    }

    historico_registrar(b,r);

    if (no == b->inicio) {
        return ;
    }

    // retirando o noh da lista
    if (b->invertido) {
        ant = no->proximo;
        prox = no->anterior;

        ant->anterior = prox;
        prox->proximo = ant;
    }
    else {
        ant = no->anterior;
        prox = no->proximo;

        ant->proximo = prox;
        prox->anterior = ant;
    }

    // inserir o noh no topo  
    if (b->invertido) {
        ultimo = b->inicio->proximo;

        ultimo->anterior = no;
        no->proximo = ultimo;

        no->anterior = b->inicio;
        b->inicio->proximo = no;
    }
    else {
        ultimo = b->inicio->anterior;

        ultimo->proximo = no;
        no->anterior = ultimo;

        no->proximo = b->inicio;
        b->inicio->anterior = no;
    }

    b->inicio = no;
    return ;
}

/* Inverte o baralho inteiro. */
void baralho_vira(BARALHO *b) {
    REGISTRO r;
    NO *novo_inicio; //ponteiro auxiliar pro novo topo do baralho

    //tratamento de erro
    if (b == NULL) {
        return ;
    }

    //registra as informacoes
    r.operacao = OP_VIRA;
    r.no = NULL;
    r.antigo_inicio = b->inicio;
    r.antecessor = NULL;
    r.k = 0;

    historico_registrar(b, r);

    //novo topo do baralho
    if (b->invertido == 1) {
        novo_inicio = b->inicio->proximo;
    } 
    else {
        novo_inicio = b->inicio->anterior;
    }       

    //inverte a ordenacao
    b->invertido = !b->invertido;
    //atualiza o 'inicio' para o novo topo
    b->inicio = novo_inicio;
    return ;
}

/* inverte somente as k cartas do topo. */
void baralho_viratopo(BARALHO *b, int k){
    REGISTRO r; 
    NO *esquerda, *direita;
    int i;
    
    if(b == NULL){
        return ;
    }

    r.operacao = OP_VIRATOPO; /* diz que a operacao realizada foi a viratopo. */
    r.no = NULL;
    r.antigo_inicio = NULL;
    r.antecessor = NULL;
    r.k = k; /* guarda quantas cartas foram viradas*/

    historico_registrar(b, r); /* salva essa informacao no historico */

    esquerda = b->inicio;
    direita = b->inicio;

    /* encontra a k-esima carta. */
    for(i = 1; i < k; i++){
        if(b->invertido){
            direita = direita->anterior; /* caminha para tras */
        }
        else{
            direita = direita->proximo; /* caminha para frente */
        }
    }

    /* troca rotulo das extremidades. cada troca acerta duas cartas, entao bastam k/2 trocas */
    for (i = 0; i < k / 2; i++ ){
        int rotulo = esquerda->rotulo; /* guarda temporariamente o rotulo da carta da esquerda para nao perde-lo na substituicao */

        esquerda->rotulo = direita->rotulo;
        direita->rotulo = rotulo;

        /* atualiza a referencia de onde cada carta esta no vetor geral do baralho. */
        b->vetor_rotulos[esquerda->rotulo] = esquerda; 
        b->vetor_rotulos[direita->rotulo] = direita;

        if (b->invertido){
            esquerda = esquerda->anterior;
            direita = direita->proximo;
        }
        else{
            esquerda = esquerda->proximo;
            direita = direita->anterior;
        }
    }
    return ;
}

/* desfaz a operacao mais recente */
void baralho_desfaz(BARALHO *b) {
    REGISTRO r;
    NO *no, *ant, *prox, *ultimo;
    int i;

    if (b == NULL || !historico_retirar(b, &r)) { // se chamar DESFAZ com o historico vazio, nao acontece nada
        return ;
    }

    switch (r.operacao) {
        case OP_CORTA:
            // o topo volta a ser a carta que estava no topo antes do corte
            b->inicio = r.no;
            break;

        case OP_SOBE:
            no = r.no;

            // se a carta ja estava no topo, o SOBE nao mudou nada
            if (no == r.antigo_inicio) {
                break;
            }
            
            // retira a carta do topo atual
            if (b->invertido) {
                ant = no->proximo;
                prox = no->anterior;

                ant->anterior = prox;
                prox->proximo = ant;

            }
            else {
                ant = no->anterior;
                prox = no->proximo;

                ant->proximo = prox;
                prox->anterior = ant;
            }

            // reinsere a carta apos seu antigo antecessor 
            ant = r.antecessor;

            if (b->invertido) {
                prox = ant->anterior;

                ant->anterior = no;
                no->proximo = ant;

                no->anterior = prox;
                prox->proximo = no;
            }
            else {
                prox = ant->proximo;

                ant->proximo = no;
                no->anterior = ant;

                no->proximo = prox;
                prox->anterior = no;
            }

            b->inicio = r.antigo_inicio;
            break;
        
        case OP_VIRA:
            // virar de novo desfaz o VIRA: a carta do fundo volta ao topo e o sentido volta ao anterior
            if (b->invertido) {
                no = b->inicio->proximo;
            }
            else {
                no = b->inicio->anterior;
            }

            b->invertido = !b->invertido; // inverte o valor da flag
            b->inicio = no;
            break;

        case OP_VIRATOPO:
            // virar as mesmas k cartas do topo de novo desfaz o VIRATOPO
            no = b->inicio;
            ultimo = b->inicio;

            // encontra a k-esima carta
            for (i = 1; i < r.k; i++) {
                if (b->invertido)
                    ultimo = ultimo->anterior;
                else
                    ultimo = ultimo->proximo;
            }

            for (i = 0; i < r.k / 2; i++) { // cada troca acerta duas cartas, entao bastam k/2 trocas
                int rotulo = no->rotulo;

                no->rotulo = ultimo->rotulo;
                ultimo->rotulo = rotulo;

                // atualiza o vetor auxiliar com os novos enderecos das duas cartas
                b->vetor_rotulos[no->rotulo] = no;
                b->vetor_rotulos[ultimo->rotulo] = ultimo;

                if (b->invertido) {
                    no = no->anterior;
                    ultimo = ultimo->proximo;
                } else {
                    no = no->proximo;
                    ultimo = ultimo->anterior;
                }
            }
            break;

    }
    return ;
}

/* devolve o rotulo da carta que esta na posicao p */
int baralho_carta(BARALHO *b, int p) {
    NO *atual;
    int i;

    if (b == NULL || p < 1 || p > b->tamanho) {
        return 0;
    }

    atual = b->inicio; /* comeca pelo topo */

    /* anda p - 1 cartas no sentido atual do baralho */
    for (i = 1; i < p; i++) {
        if (b->invertido) {
            atual = atual->anterior;
        }
        else {
            atual = atual->proximo;
        }
    }

    return atual->rotulo;
}

/* devolve a posicao da carta x, contando a partir do topo */
int baralho_posicao(BARALHO *b, int x) {
    NO *atual;
    int p;

    if (b == NULL || x < 1 || x > b->tamanho) {
        return 0;
    }

    atual = b->inicio; /* comeca pelo topo */

    /* anda pelo baralho ate encontrar o no da carta x, guardado no vetor auxiliar */
    for (p = 1; p <= b->tamanho; p++) {
        if (atual == b->vetor_rotulos[x]) {
            return p;
        }

        if (b->invertido) {
            atual = atual->anterior;
        }
        else {
            atual = atual->proximo;
        }
    }
    return 0;
}

/* imprime os rotulos do topo ao fundo, separados por um espaco */
void baralho_mostra(BARALHO *b){
    NO *atual; /* ponteiro auxiliar que caminha pelas cartas */
    int i;

    if (b == NULL){
        return ;
    }

    atual = b->inicio; /* comeca apontando para o inicio do baralho */

    for (i = 0; i < b->tamanho; i++){
        if (i > 0){
            printf(" ");
        }

        printf("%d", atual->rotulo);

        if (b->invertido){
            atual = atual->anterior;
        }
        else{
            atual = atual->proximo;
        }
    }

    printf("\n");
    return ;
}
