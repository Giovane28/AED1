#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct est {
    int chave;
    struct est* esq; // NÓ FILHO esquerdo
    struct est* dir; // NÓ FILHO direito
} NO;

// Dada ABB achar prox numero
// 1. percurso em ordem com bool achou
int proxCh (NO* p, int n, bool* achou) {
    if (!p) return 0;
    if (*achou) return 0;

    int esquerda = proxCh(p->esq, n, achou);
    if (*achou) return esquerda;

    if (p->chave > n) {
        *achou = true;
        return p->chave;
    }

    return proxCh(p->dir, n, achou);
}
// 2. ou percurso decrescente

// CRIAR ARVORE DUPLAMENTE LIGADA
typedef struct NO {
    int chave;
    struct NO* esq;
    struct NO* dir;
    struct NO* pai;
} NO;

// Verificar se a arvore é cheinha
bool arvoreCheia (NO* p) {
    if (!p) return true;

    if (!p->esq && !p->dir) return true;
    if (!p->esq || !p->dir) return false;

    bool ok = arvoreCheia(p->esq);
    if (!ok) return ok;
    return arvoreCheia(p->dir);
}

// Verificar se a árvore é assimétrica, se tiver dois filhos return false
bool arvoreAssimetrica (NO* p) {
    if (!p) return false;

    if (!p->esq && !p->dir) return false;
    if (!p->esq || !p->dir) return true;

    bool ok = arvoreAssimetrica(p->esq);
    if (!ok) return ok;
    return arvoreAssimetrica(p->dir);
}