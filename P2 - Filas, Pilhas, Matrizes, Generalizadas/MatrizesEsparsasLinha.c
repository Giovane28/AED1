#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Representação em linhas
typedef struct s {
    int chave;
    int l; // linha do no
    int c; // coluna do no
    struct s* prox;
} NO;

typedef struct {
    int MAXLIN;
    int MAXCOL;
    NO* inicio;
} MATRIZ;

NO* buscaij (MATRIZ* m, int i, int j, NO* *ant) {
    *ant = NULL;
    NO* p = m->inicio;
    while (p) {
        if (p->l == i && p->c == j) return p; // Nao zero
        if (p->l > i) return NULL; // zero
        if (p->l == i && p->c > j) return NULL; // zero
        *ant = p;
        p = p->prox;
    }
    return NULL;
}

//    ATUAL   INSERIR
// 1. NULL       0
// 2. NULL      !=0
// 3. !=NULL     0
// 4. !=NULL    !=0
void atribuirij (MATRIZ* m, int i, int j, int valor) {
    NO* ant;
    NO* atual = buscaij(m, i, j, &ant);
    if (!atual && valor == 0) return; // 1 nao tem nada e nao queremos inserir nada
    if (atual && valor != 0) { // 4 ja tem algo e queremos apenas trocar o valor, sem malloc
        atual->chave = valor;
        return;
    }
    if (atual && valor == 0) { // 3 queremos setar algo existente pra 0 = EXCLUIR
        if(!ant) m->inicio = atual->prox;
        else ant->prox = atual->prox;
        free(atual);
        return;
    }
    if (!atual && valor != 0) { // 2 INSERIR
        NO* novo = (NO*) malloc(sizeof(NO));
        novo->chave = valor;
        novo->l = i;
        novo->c = j;
        if (ant) {
            novo->prox = ant->prox;
            ant->prox = novo;
        } else {
            novo->prox = m->inicio;
            m->inicio = novo;
        }
        return;
    }
}

// EX1: Dada uma coluna j, retornar a soma dos seus elementos
int somaColuna (MATRIZ* m, int j) {
    NO* p = m->inicio;
    int soma = 0;
    while (p) {
        if (p->c == j) soma = soma + p->chave;
        p = p->prox;
    }
    return soma;
}

// 1. Duas linhas zeradas?
// 2. Uma linha zerada e a outra nao
// 3. l2 fim da lista
// 4. l1 maior?
// 5. l2 maior?
bool linhasIdenticas (MATRIZ* m, int l1, int l2) {
    NO* p1  = m->inicio;
    while (p1) {
        if (p1->l == l1) break;
        if (p1->l > l1) {
            p1 = NULL;
            break;
        }
        p1 = p1->prox;
    }
    NO* p2  = m->inicio;
    while (p2) {
        if (p2->l == l2) break;
        if (p2->l > l2) {
            p1 = NULL;
            break;
        }
        p2 = p2->prox;
    }
    while (p1 && p2) {
        if (p1->l != l1 || p2->l != l2) break;
        if (p1->c != p2->c || p1->chave != p2->chave) return false;
        p1 = p1->prox;
        p2 = p2->prox;
        if (!p1 && !p2) return true;
        if (!p1 || p1->l != l1) {
            if (!p2 || p2->l != l2) return true;
            else return false;
        }
        if (!p2 || p2->l != l2) {
            if (!p1 || p1->l != l1) return true;
            else return false;
        }
    }
    if (!p1 && !p2) return true;
    else return false;

    // if (!p1 && !p2) return true;
    // while (p1 && p1->l == l1) {
    //     if (!p2 || p2->l != l2) return false; // linha 1 maior
    //     if (p1->c != p2->c || p1->chave != p2->chave) return false;
    //     p1 = p1->prox;
    //     p2 = p2->prox;
    // }
    // if (!p2 || p2->l != l2) return true; // linha 2 maior
    // else return false;
}