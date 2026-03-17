#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct est {
    int chave;
    struct est* esq; // NÓ FILHO esquerdo
    struct est* dir; // NÓ FILHO direito
} NO;

// FUNCOES ARVORE BIN
NO* inserir (NO* raiz, int chave, int lado, NO* pai, bool* ok) { // lado-> 1=esq 2=dir
    *ok = false;
    if (raiz && !pai) return raiz;
    if (lado == 1 && pai && pai->esq) return raiz;
    if (lado == 2 && pai && pai->dir) return raiz;
    NO* novo = (NO*) malloc(sizeof(NO));
    novo->chave = chave;
    novo->esq = NULL;
    novo->dir = NULL;
    *ok = true;
    if (!pai) return novo; // acabamos de criar a raiz da arvore
    if (lado == 1) pai->esq = novo;
    else pai->dir = novo; // lado == 2
    return raiz;
}

void percursoEmNivel (NO* raiz) {
    FILA* f;
    f->inicio = NULL;
    entrarFila(&f, raiz);
    while (f->inicio) {
        NO* p = sairFila(&f);
        printf("%d", p->chave);
        if (p->esq) entrarFila(&f, p->esq);
        if (p->dir) entrarFila(&f, p->dir);
    }
}

void buscaEmNivel (NO* raiz, int ch) {
    FILA* f;
    f->inicio = NULL;
    NO* p = NULL;
    entrarFila(&f, raiz);
    while (f->inicio) {
        NO* p = sairFila(&f);
        if (p->chave == ch) break;
        if (p->esq) entrarFila(&f, p->esq);
        if (p->dir) entrarFila(&f, p->dir);
    }
    while (f->inicio) sairFila(&f);
    return p;
}

// EX1: retornar pai de ch

// EX2: visitar apenas os n primeiros elementos

// EX3: visitar apenas os n primeiros niveis

// PERCURSOS
// PRÉ-ORDEM: visitar - esq - dir
// EM ORDEM: esq - visitar - dir
// PÓS-ORDEM: esq - dir - visitar
// convencao esquerda antes de dir

void preOrdem (NO* p) {
    PILHA pi;
    pi.topo = NULL;
    while (p) {
        while (p) {
            visitar(p);
            if (p->dir) push(&pi, p->chave);
            p = p->esq;
        }
        p = pop(&pi); // NULL se vazia
    }
}

void preOrdemRec (NO* P) {
    if (p) {
        visitar(p);
        preOrdem(p->esq);
        preOrdem(p->dir);
    }
}

int contar (NO* p) {
    if (!p) return 0;
    return 1 + contar(p->esq) + contar(p->dir);
}
// ou:
// if (p) {
//     int esq = contar(p->esq);
//     int dir = contar(p->dir);
//     return 1 + esq + dir;
// }
// else return 0;

void contar (NO* p, int* cont) {
    if (p) {
        *cont = *cont + 1;
        contar(p->esq, cont);
        contar(p->dir, cont);
    }
}

void busca (NO* p, int ch, NO* *resp, bool* achou) { // resp = NULL, achou = false
    if (p && !*achou) {
        if (p->chave == ch) {
            *resp = p;
            *achou = true;
            return;
        }
        busca(p->esq, ch, resp, achou);
        if (*achou) return; // para nao ter que fazer todo o processo na direita se ja achou na esquerda
        busca(p->dir, ch, resp, achou);
    }
}

void acharPai (NO* p, int ch, NO* *resp, bool* achou) {
    if (p && !*achou) {
        if ((p->esq && p->esq->chave == ch) || (p->dir && p->dir->chave == ch)) {
            *resp = p;
            *achou = true;
            return;
        }
        if (p->chave == ch) {
            *achou = true;
            return; // pai NULL, pq e a raiz
        }
        acharPai(p->esq, ch, resp, achou);
        if (!*achou) acharPai(p->dir, ch, resp, achou);
    }
}

void removerPrimeiraFolha (NO* raiz, NO* p, bool* fim) { // p = raiz
    if (p && !fim) {
        if (p->esq && !p->esq->esq && !p->esq->dir) {
            free(p->esq);
            p->esq = NULL;
            *fim = true;
            return;
        }
        if (p->dir && !p->dir->esq && !p->dir->dir) {
            free(p->dir);
            p->dir = NULL;
            *fim = true;
            return;
        }
        if (!p->esq && !p->dir) { // caso especial -> raiz é a primeira folha
            free(p);
            *raiz = NULL;
            *fim = true;
            return;
        }
        removerPrimeiraFolha(raiz, p->esq, fim);
        if(*fim) return;
        removerPrimeiraFolha(raiz, p->dir; fim);
    }
}

// Exercícios:
// 1- Criar uma lista ligada com todos os nós interiores
// 2- Destruir árvore
// 3- Comparar 2 árvores retornando true or false
// 4- Criar uma cópia

int main () {
    NO* raiz = NULL; // Sem struct para a arvore pois dificulta recursividade

    return 0;
}