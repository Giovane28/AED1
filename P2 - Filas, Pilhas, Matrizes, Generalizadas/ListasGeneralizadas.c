#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct estrutura {
    struct estrutura* prox; // próximo da lista
    union {
        int chave;
        struct estrutura* sublista; // o NO vai guardar o endereço do primeiro elemento da sublista!
    };
    int tipo; // 1=chave 2=sublista
} NO;

void exibirChaves (NO* p) {
    while (p) {
        if (p->tipo == 1) printf("%d", p->chave);
        else exibirChaves(p->sublista);
        p = p->prox;
    }
}

void contarChaves (NO* p, int* soma) { // soma inicializado em 0
    if (p) {
        if (p->tipo == 1) *soma++;
        else contarChaves(p->sublista, soma);
        contarChaves(p->prox, soma);
    }
}

void exibirNChaves (NO* p, int* n) {
    while (p && *n > 0) {
        if (p->tipo == 1) {
            printf("%d", p->tipo);
            *n--;
        }
        else exibirNChaves(p->sublista, n);
        p = p->prox;
    }
}

bool listasIguais (NO* p1, NO* p2) {
    if (!p1 && !p2) return true;
    if ((p1 && !p2) || (!p1 && p2)) return false;
    if (p1->tipo != p2->tipo) return false;
    if (p1->tipo == 1) { // p2->tipo tambem é 1 pelas verificacoes acima
        if (p1->chave != p2->chave) return false;
    }
    else { // p1->tipo == 2 e p2->tipo == 2
        bool ok = listasIguais(p1->sublista, p2->sublista);
        if (!ok) return false;
    }
    return listasIguais(p1->prox, p2->prox);
}

NO* copia (NO* p) {
    if (!p) return NULL;
    NO* novo = (NO*) malloc(sizeof(NO));
    novo->tipo = p->tipo;
    if (p->tipo == 1) novo->chave = p->chave;
    else novo->sublista = copia(p->sublista);
    novo->prox = copia(p->prox);
    return novo;
}