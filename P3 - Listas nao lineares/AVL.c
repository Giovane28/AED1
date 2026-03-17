#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int pb (NO* p) {
    if(!p) return 0;
    if(!p->esq && !p->dir) return 0;
    int hD = altura(p->dir);
    int hE = altura(p->esq);
    return hD - hE // PONTOOOO DE BALANCEAMENTOOOOOO
}

typedef struct est {
    int chave;
    int bal; // NOVIDADE! balanceamento
    struct est* esq; // NÓ FILHO esquerdo
    struct est* dir; // NÓ FILHO direito
} NO;

bool ehAVL (NO* p) {
    if (!p) return true;
    if (p->bal > 1 || p->bal < -1) return false;
    bool ok = ehAVL(p->esq);
    if (!ok) return false;
    return ehAVL(p->dir);
}

NO* rotacaoL (NO* p) {
    NO* u;
    NO* v;
    u = p->esq;
    if (u->bal == -1) {
        // LL
        p->esq = u->dir;
        u->dir = p;
        p->bal = 0;
        u->bal = 0;
        p = u;
    }
    else {
        // LR
        v = u->dir;
        u->dir = v->esq;
        v->esq = u;
        p->esq = v->dir;
        v->dir = p;
        if (v->bal == -1) p->bal = 1;
        else p->bal = 0;
        if (v->bal == 1) u->bal = -1;
        else u->bal = 0;
        v->bal = 0;
        p = v;
    }

    return p;
}

NO* rotacaoR (NO* p) {
    NO* u;
    NO* v;
    u = p->dir;
    if (u->bal == -1) {
        // RR
        p->dir = u->esq;
        u->esq = p;
        p->bal = 0;
        u->bal = 0;
        p = u;
    }
    else {
        // RL
        v = u->esq;
        u->esq = v->dir;
        v->dir = u;
        p->dir = v->esq;
        v->esq = p;
        if (v->bal == 1) p->bal = -1;
        else p->bal = 0;
        if (v->bal == -1) u->bal = 1;
        else u->bal = 0;
        v->bal = 0;
        p = v;
    }
    return p;
}

NO* inserirAVL (NO* p, int ch, bool* ajustar) {
    if (!p) {
        NO* novo = (NO*) malloc(sizeof(NO));
        novo->chave = ch;
        novo->esq = NULL;
        *ajustar = true;
        novo->bal = 0;
        return novo;
    }
    if (p->chave > ch) {
        p->esq = inserirAVL (p->esq, ch, ajustar);
        if (*ajustar) {
            switch (p->bal) {
                case 1: p->bal = 0;
                        *ajustar = false;
                        break;
                case 0: p->bal = -1;
                        break;
                case -1: p->bal = rotacaoL(p);
                        *ajustar = false;
                        break;
            }
            return p;
        }
        p->dir = inserirAVL (p->dir, ch, ajustar);
        if (*ajustar) {
            switch (p->bal) {
                case -1: p->bal = 0;
                        *ajustar = false;
                        break;
                case 0: p->bal = 1;
                        break;
                case 1: p->bal = rotacaoR(p);
                        *ajustar = false;
                        break;
            }
            return p;
    }
}