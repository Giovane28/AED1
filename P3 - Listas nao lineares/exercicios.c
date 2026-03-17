#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct est {
    int chave;
    struct est* esq; // NÓ FILHO esquerdo
    struct est* dir; // NÓ FILHO direito
} NO;

typedef struct estrL {
    int chave;
    struct estrL *prox;
} NOL;

// - CRIAR UMA LISTA AS PRIMEIRAS N CHAVES MAIOR QUE X
NOL* listaNChavesMaiores (NO* p, int n, int x, int* cont, NOL* *ant) {

    if (!p || *cont >= n) return NULL;
     
    NOL* esquerda = listaNChavesMaiores (p->esq, n, x, cont, ant);

    if (p->chave > x && *cont < n) {
        NOL* novo = (NOL*) malloc(sizeof(NOL));
        novo->chave = p->chave;
        novo->prox = NULL;
        (*cont)++;
        if (*ant) (*ant)->prox = novo;
        else esquerda = novo;
        *ant = novo;
    }

    if (*cont >= n) return esquerda;

    listaNChavesMaiores (p->dir, n, x, cont, ant);

    return esquerda;
}

void listaChaves (NO* p, int n, int x, int* cont, NOL* *ant, NOL* *lista) {
    if (!p || *cont >= n) return;

    listaChaves(p->esq, n, x, cont, ant, lista);

    if (p->chave > x && *cont < n) {
        NOL* novo = (NOL*) malloc(sizeof(NOL));
        novo->chave = p->chave;
        novo->prox = NULL;
        (*cont)++;
        if (*ant) (*ant)->prox = novo;
        else *lista = novo;
        *ant = novo;
    }

    if (*cont >= n) return;

    listaChaves(p->dir, n, x, cont, ant, lista);
}

// - PERCURSO COM CONDIÇÃO DE PARADA
// - CRIAR UMA LISTA DAS CHAVES ANTERIORES A UMA CH, NUMA ARVORE ABB
void listaAnteriores (NO* p, int ch, NOL* *ant, NOL* *inicio) {
    if (!p) return;

    if (p->chave > ch) {
        listaAnteriores(p->esq, ch, ant, inicio);
    }
    else {
        listaAnteriores(p->esq, ch, ant, inicio);

        NOL* novo = (NOL*) malloc(sizeof(NOL));
        novo->chave = p->chave;
        novo->prox = NULL;
        if (*ant) (*ant)->prox = novo;
        else *inicio = novo;
        *ant = novo;
    
        listaAnteriores(p->dir, ch, ant, inicio);
    }
}