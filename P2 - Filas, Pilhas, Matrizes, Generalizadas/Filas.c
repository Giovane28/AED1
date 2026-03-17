#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 300

// DINAMICA :)
typedef struct s {
    int chave;
    struct s* prox;
} NO;

typedef struct {
    NO* inicio;
    NO* fim;
} FILA_DIN;

// ESTATICA :(
typedef struct {
    int chave;
} REGISTRO;

typedef struct {
    REGISTRO A[MAX];
    int inicio;
    int fim;
} FILA_EST; // :(

// REFERENTES A FILA DINÂMICA
void inicializar (FILA_DIN* f) {
    f->inicio = NULL;
    f->fim = NULL;
}

bool entrarFila (FILA_DIN* f, int ch) {
    NO* novo = (NO*) malloc(sizeof(NO));
    if (!novo) return false;
    novo->chave = ch;
    novo->prox = NULL;
    if (f->fim) f->fim->prox = novo;
    else f->inicio = novo;
    f->fim = novo;
    return true;
}

int sairFila (FILA_DIN* f) { // retorna ou a chave para ser usada ou -1
    if (!f->inicio) return -1;
    int resp = f->inicio->chave;
    NO* aux = f->inicio;
    f->inicio = f->inicio->prox;
    free(aux);
    if (!f->inicio) f->fim = NULL;
    return resp;
}

// REFERENTES A FILA ESTÁTICA
void inicializar (FILA_EST* f) {
    f->inicio = -1;
    f->fim = -1;
}

bool filaCheia (FILA_EST* f) {
    if (f->inicio - 1 == f->fim) return true;
    if (f->inicio == 0 && f->fim == MAX-1) return true;
    return false;
}

bool entrarFilaE (FILA_EST* f, int ch) {
    if (filaCheia(f)) return false;
    f->fim = (f->fim + 1) % MAX;
    f->A[f->fim].chave = ch;
    if (f->inicio == -1) f->inicio = f->fim;
}

int sairFilaE (FILA_EST* f) {
    if (f->inicio == -1) return -1;
    int resp = f->A[f->inicio].chave;
    if (f->inicio == f->fim) {
        f->inicio = -1;
        f->fim = -1;
    }
    else f->inicio = (f->inicio + 1) % MAX;
    return resp;
}


// DOUBLE ENDED QUEUE - DEQUE
typedef struct s {
    int chave;
    struct s* prox;
    struct s* ant;
} NO2;

typedef struct {
    NO2* inicio1;
    NO2* inicio2;
} DEQUE;

void entrar1 (DEQUE* d, int ch) {
    NO2* novo = (NO2*) malloc(sizeof(NO2));
    novo->chave = ch;
    novo->ant = NULL;
    novo->prox = d->inicio1;
    if (d->inicio1) d->inicio1->ant = novo;
    else d->inicio2 = novo;
    d->inicio1 = novo;
}

void entrar2 (DEQUE* d, int ch) {
    NO2* novo = (NO2*) malloc(sizeof(NO2));
    novo->chave = ch;
    novo->prox = NULL;
    novo->ant = d->inicio2;
    if (d->inicio2) d->inicio2->prox = novo;
    else d->inicio1 = novo;
    d->inicio2 = novo;
}

int sair1 (DEQUE* d) {
    if (d->inicio1 == NULL) return -1;
    int resp = d->inicio1->chave;
    NO2* aux = d->inicio1;
    d->inicio1 = d->inicio1->prox;
    free(aux);
    if (!d->inicio1) d->inicio2 = NULL;
    else d->inicio1->ant = NULL;
}

int sair2 (DEQUE* d) {
    if (d->inicio2 == NULL) return -1;
    int resp = d->inicio2->chave;
    NO2* aux = d->inicio2;
    d->inicio2 = d->inicio2->ant;
    free(aux);
    if (!d->inicio2) d->inicio1 = NULL;
    else d->inicio2->prox = NULL;
}