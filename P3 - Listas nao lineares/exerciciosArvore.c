#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct est {
    int chave;
    struct est* esq; // NÓ FILHO esquerdo
    struct est* dir; // NÓ FILHO direito
} NO;

// Ex1: retornar pai de ch
NO* paiCh (NO* p, int ch) {
    if(!p) return NULL;
    if(p->chave == ch) return NULL; 
    if (p->esq && p->esq->chave == ch) return p->esq;
    if (p->dir && p->dir->chave == ch) return p->dir;

    NO* q = paiCh(p->esq, ch);
    if (q) return q;

    return paiCh(p->dir, ch);
}

// Ex2: Visitar apenas os n primeiros elementos
// vou fazer EM ORDEM
void printNElementos (NO* p, int n, int* contador) { // contador inicializado 0
    if (p && *contador < n) {
        printNElementos(p->esq, n, contador);
        printf("%d ", p->chave);
        (*contador)++;
        if (*contador == n) return;
        printNElementos(p->dir, n, contador);
    }
}

// Ex3: Visitar apenas os n primeiros NÍVEIS
void visitaNNiveis (NO* p, int n, int nivel) {
    if (p && nivel <= n) {
        printf("%d ", p->chave); 
        visitaNNiveis(p->esq, n, nivel+1);
        visitaNNiveis(p->dir, n, nivel+1);
    }
}

// Outro dia

// Ex1: Criar uma lista ligada com todos os nós interiores
typedef struct estrL {
    int chave;
    struct estrL *prox;
} NOL;

NOL* listaInteriores (NO* p) {
    if (!p) return NULL;
    if (!p->esq && !p->dir) return NULL;

    NOL* esquerda = listaInteriores(p->esq);
    NOL* novo = (NOL*) malloc(sizeof(NOL));
    novo->chave = p->chave;
    novo->prox = NULL;

    if (esquerda) {
        NOL* aux = esquerda;
        while (aux->prox) aux = aux->prox;
        aux->prox = novo;
    }
    novo->prox = listaInteriores(p->dir);

    if (esquerda) return esquerda;
    else return novo;
}

// Ex2: Destruir árvore
void desmatar (NO* p) {
    if (p) {
        desmatar(p->esq);
        desmatar(p->dir);
        free(p);
    }
}

// Ex3: Comparar 2 árvores retornando true or false
bool arvoresIguais (NO* p1, NO* p2) {
    if (!p1 && !p2) return true;
    if (!p1) return false;
    if (!p2) return false;
    if (p1->chave != p2->chave) return false;
    bool ok = arvoresIguais(p1->esq, p2->esq);
    if (!ok) return false;
    return arvoresIguais(p1->dir, p2->dir);
}

// Ex4: Criar uma cópia
NO* copia (NO* p) {
    if (!p) return NULL; 

    NO* novo = (NO*) malloc(sizeof(NO));
    novo->chave = p->chave;
    // Mais demais campos

    novo->esq = copia(p->esq);
    novo->dir = copia(p->dir);

    return novo;
}

int main () {

    return 0;
}