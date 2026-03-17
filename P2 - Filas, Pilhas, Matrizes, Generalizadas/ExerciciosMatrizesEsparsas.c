#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAXLIN 5
#define MAXCOL 5

// Representação em listas cruzadas
typedef struct s {
    int info;
    int l; // linha do no
    int c; // coluna do no
    struct s* proxC;
    struct s* proxL;
} NO_LC;

typedef struct {
    NO_LC* lin[MAXLIN]; // vetor de ponteiros de nó, guarda o inicio de cada linha, exemplo: lin[0] aponta para o primeiro da nao nulo da linha 0
    NO_LC* col[MAXCOL]; // vetor de ponteiros de nó, guarda o inicio de cada coluna, exemplo: col[0] aponta para o primeiro da nao nulo da coluna 0
} LISTAS;

// Representação em linhas
typedef struct s {
    int chave;
    int l; // linha do no
    int c; // coluna do no
    struct s* prox;
} NO_RL;

typedef struct {
    int maxlin;
    int maxcol;
    NO_RL* inicio;
} MATRIZ;

// EX 1: verificar se duas matrizes são identicas
// Uma representada em linhas e outra cruzada
bool iguais (MATRIZ* m1, LISTAS* m2) {
    int i;
    NO_RL* p1 = m1->inicio;
    for (i = 0; i < MAXLIN; i++) {
        NO_LC* p2 = m2->lin[i];
        while (p2) {
            if (!p1) return false;
            if (p1->chave != p2->info ||
                p1->l != p2->l || 
                p1->c != p2->c)
                return false;
            p2 = p2->proxC;
            p1 = p1->prox;
        }
        if (p1) return false;
        return true;
    }
}

// Algumas funcoes em matrizes esparsas usando RECURSAO
void exibir (NO_RL* p) {
    if (p) {
        printf("%d ", p->chave);
        exibir(p->prox);
    }
}

void exibirReverso (NO_RL* p) {
    if (p) {
        exibir(p->prox);
        printf("%d ", p->chave);
    }
}

void inverter (NO_RL* ant, NO_RL* p, NO_RL* *inicio) {
    if (p) {
        inverter(p, p->prox, inicio);
        p->prox = ant;
    }
    else *inicio = ant;
}