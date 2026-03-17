#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 300

typedef struct s {
    int chave;
    struct s* prox;
} NO;

typedef struct {
    NO* topo;
} PILHA;

bool push (PILHA* pi, int ch) {
    NO* novo = (NO*) malloc(sizeof(NO));
    if(!novo) return false; // overflow
    novo->chave = ch;
    novo->prox = pi->topo;
    pi->topo = novo;
    return true;
}

int pop (PILHA* pi) {
    if (!pi->topo) return -1; // underflow
    int resp = pi->topo->chave;
    NO* aux = pi->topo;
    pi->topo = pi->topo->prox;
    free(aux);
    return resp;
}

//PILHA ESTÁTICA :(
typedef struct {
    int topo;
    int A[MAX];
} PILHA_EST;

bool pushE (PILHA_EST* pi, int ch) {
    if (pi->topo == MAX-1) return false; // overflow
    pi->topo++;
    pi->A[pi->topo] = ch;
    return true;
}

int popE (PILHA_EST* pi) {
    if (pi->topo < 0) return -1;
    int resp = pi->A[pi->topo];
    pi->topo--;
    return resp;
}

// DUAS PILHAS ESTÁTICAS EM UM MESMO VETOR
// Uma no começo cresce pra direita outra no fim cresce pra esquerda
typedef struct {
    int topo1;
    int topo2;
    int A[MAX];
}PILHADUPLA;

void inicializar (PILHADUPLA* pi) {
    pi->topo1 = -1;
    pi->topo2 = MAX;
}

bool vetorCheio (PILHADUPLA* pi) {
    if(pi->topo1 + 1 == pi->topo2) return true;
    return false;
}

bool pushN (PILHADUPLA* pi, int n, int ch) {
    if (n < 1 || n > 2) return false;
    if (vetorCheio(pi)) return false;
    if (n==1) {
        pi->topo1++;
        pi->A[pi->topo1] = ch;
    } else { // n==2
        pi->topo2--;
        pi->A[pi->topo2] = ch;
    }
    return true;
}

int popN (PILHADUPLA* pi, int n) {
    if (n < 1 || n > 2) return -1;
    int resp;
    if (n==1) {
        if (pi->topo1 < 0) return -1;
        resp = pi->A[pi->topo1];
        pi->topo1--;
    } else {
        if (pi->topo2 >= MAX) return -1;
        resp = pi->A[pi->topo2];
        pi->topo2++;
    }
    return resp;
}

// PILHAS DANÇANTES
#define NP 5 // exemplo, 6 pilhas no mesmo vetor
typedef struct {
    int A[MAX];
    int base[NP+1]; // 0 ... 4 + 1 fictícia
    int topo[NP+1];
}NP_PILHAS;

void inicializar (NP_PILHAS* pi) {
    int i;
    for (i = 0; i <= NP; i++) {
        pi->base[i] = i*(MAX/NP)-1;
        pi->topo[i] = pi->base[i];
    }
}

bool pilhaKCheia (NP_PILHAS* pi, int k) {
    if (pi->topo[k] == pi->base[k+1]) return true; // utilidade da base ficitica
    else return false;
}

void deslocarKDireita (NP_PILHAS* pi,  int k) {
    if (k < 1 || k >= NP) return;
    if (pilhaKCheia(pi, k)) return;
    int i;
    for (i = pi->topo[k]; i > pi->base[k]; i--) {
        pi->A[i+1] = pi->A[i];
    }
    pi->topo[k]++;
    pi->base[k]++;
}

void deslocarKEsquerda (NP_PILHAS* pi,  int k) {
    if (k <= 1 || k > NP) return;
    if (pilhaKCheia(pi, k)) return;
    int i;
    for (i = pi->base[k]; i < pi->topo[k]; i++) {
        pi->A[i] = pi->A[i+1];
    }
    pi->topo[k]--;
    pi->base[k]--;
}

int kpop (NP_PILHAS* pi, int k) {
    if (k < 0 || k >= MAX) return -1;
    if (pi->topo[k] == pi->base[k]) return -1;
    pi->topo[k]--;
    return pi->A[pi->topo[k] + 1];
}

bool pushK (NP_PILHAS* pi, int k, int ch) {
    if (k < 0 || k >= MAX) return false;
    int i;
    if(pilhaKCheia(pi, k)) {
        for (i = NP - 1; i > k; i--) {
            deslocarKDireita(pi, i);
        }
    }
    if(pilhaKCheia(pi, k)) {
        for (i = 0; i <= k; i++) {
            deslocarKEsquerda(pi, i);
        }
    }
    if(pilhaKCheia(pi, k)) return false;
    pi->topo[k]++;
    pi->A[pi->topo[k]] = ch;
    return true;
}