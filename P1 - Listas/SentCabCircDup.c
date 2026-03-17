// USANDO LISTA LIGADA DINÂMICA

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct s { // Equivalente ao registro
    int chave;
    // Mais campos
    struct s* prox;
    struct s* ant; // DUPLAMENTE LIGADA
} NO;

typedef struct { // Como tem apenas um campo não precisaria dessa struct
    NO* inicio;
    NO* cab; // NO CABECA
    NO* sent; // NO SENTINELA
} Lista;

// BUSCA USADA EM ALGUMAS FUNCOES
NO* busca (Lista* l, int ch, NO* *ant) {
    *ant = NULL;
    NO* p = l -> inicio;
    while (p) {
        if (p -> chave == ch) return p;
        if (p -> chave > ch) return NULL; // ORDENADA
        *ant = p;
        p = p -> prox;
    }
    return NULL;
}

// Sentinela -> Marca o fim da lista, último elemento aponta para ele e não para NULL
// Nó cabeça -> Aponta para o início da lista, logo o primeiro elemento também tem um anterior (cabeça)
// Com circularidade -> Último elemento aponta para o primeiro
// Além do campo prox tem um campo ant, duplica o quanto é armazenado, facilita percorrer a lista de trás para frente
// Podem se mesclar, mas circularidade + sentinela não faz muito sentido

// SENTINELA
// NO BUSCA 
// while (p) {
//     if (p -> chave == ch) return p;
//     p = p -> prox
// }
// muda para 
// while (p-> chave != ch) {
//     if (p = l -> sent) return NULL;
//     else return p;
// }
void inicializar (Lista* l) {
    l -> sent = (NO*) malloc(sizeof(NO));
    l -> inicio = l -> sent;
}
void anexarAoFinal (Lista* l, int ch) {
    NO* novo = (NO*) malloc(sizeof(NO));
    novo -> chave = ch;
    novo -> prox = l-> sent;
    NO* p = l -> inicio;
    NO* fim = NULL;
    while (p) {
        fim = p;
        p = p -> prox;
    }
    if (fim) fim -> prox = novo; 
    else l -> inicio = novo;
}

// CIRCULARIDADE
// while (p) {
//     if (p -> prox = l -> inicio) break;
//     p = p-> prox;
// }

// NÓ CABEÇA - facilita programação, sempre vai ter ant
// typedef {
//     ...
//     NO* cab;
// }

// LISTA DUPLA
// typedef struct s {
//     int chave;
//     struct s* prox;
//     struct s* ant;
// } NO_DUPLO;

// Inicializar lista CIRCULAR, DUPLA E COM CABEÇA :)
void inicializarr (Lista* l) {
    l -> cab = (NO*) malloc(sizeof(NO));
    l -> cab -> prox = l -> cab;
    l -> cab -> ant = l -> cab;
}

// EPÍLOGO

// LISTA DUPLA CABEÇA CIRCULAR
bool listaVazia (Lista* l) {
    if (l -> cab -> prox = l -> cab) return true;
    else return false;
}

void exibir (Lista* l) {
    NO* p = l -> cab -> prox;
    while (p != l -> cab) {
        printf("%d", p -> chave);
        p = p -> prox;
    }
}

bool excluir (Lista* l, int ch) {
    NO* ant;
    NO* atual = busca(l, ch, &ant);
    if (!atual) return false;
    atual -> ant -> prox = atual -> prox; // ou só ant
    atual -> prox -> ant = atual -> ant; // ou só ant
    free(atual);
    return true;
}

bool inserir (Lista* l, int ch) {
    NO* ant;
    NO* atual = busca(l, ch, &ant);
    if (atual) return false;
    NO* novo = (NO*) malloc(sizeof(NO));
    novo -> chave = ch;
    novo -> prox = ant -> prox;
    ant -> prox = novo;
    novo -> ant = ant;
    novo -> prox -> ant = novo;
    return true;
}

// EX1 exclusao em lista simples circular e com cabeça
bool excluirr (Lista* l, int ch) {
    NO* ant = l -> cab;
    NO* p = l -> cab -> prox;
    while (p != l -> cab) {
        if (p -> chave == ch) break;
        ant = p;
        p = p -> prox;
    }
    if (p == l -> cab) return false; // Resultado do while = cabeça significa que percorreu tudo e não encontrou a chave
    ant -> prox = p -> prox;
    free(p);
    return true;
}

// Destruir lista CIRCULAR DUPLA CABEÇA
void destruir (Lista* l) {
    NO* p = l -> cab -> prox;
    while (p != l -> cab) {
        NO* aux = p -> prox;
        free(p);
        p = aux;
    }
    l -> cab -> prox = l -> cab;
    l -> cab -> ant = l -> cab; // REINICIALIZAÇÃO
}

// lista DUPLA CIRCULAR: exibir em ordem reversa
void exibirReverso (Lista* l) {
    NO* p = l -> inicio -> ant;
    while (p) {
        printf("%d", p -> chave);
        p = p -> ant;
        if (p == l -> inicio -> ant) return;
    }
}

// Lista DUPLA: crie uma cópia dos primeiros N elementos
NO* copiaN (Lista* l, int n) {
    NO* resp = NULL;
    NO* fim = NULL;
    NO* p = l -> inicio;
    while (n > 0 && p) {
        NO* novo = (NO*) malloc(sizeof(NO));
        novo -> chave = p -> chave;
        novo -> ant = fim;
        novo -> prox = NULL;
        if (fim) fim -> prox = novo;
        else resp = novo;
        fim = novo;
        n--;
        p = p-> prox;
        }
    return resp;
}

int main () {

    return 0;
}