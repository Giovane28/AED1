// ABB = Árvore de Busca Binária
// Valores novos inseridos apenas na folha
// Menores na ESQUERDA
// Maiores na DIREITA
// SEM REPETICAO DE CHAVE

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct est {
    int chave;
    struct est* esq; // NÓ FILHO esquerdo
    struct est* dir; // NÓ FILHO direito
} NO;

NO* busca (NO* p, int ch, NO* *pai) {
    *pai = NULL;
    while (p) {
        if (p->chave == ch) return p;
        *pai = p;
        if (p->chave > ch) p = p->esq; // parece estranho, mas estou me referindo ao pai, se a chave do pai for maior vai pra esquerda pq quero um valor menor
        else p = p->dir;
    }
    return NULL;
}

void buscaRec (NO* p, int ch, NO* *resp) {
    if (p && !*resp) {
        if (p->chave == ch) { // preordem visitar
            *resp = p;
            return;
        }
        if (p->chave > ch) buscaRec(p->esq, ch, resp);
        else buscaRec(p->dir, ch, resp);
    }
}

bool inserir (NO* *raiz, int ch) {
    NO* pai;
    NO* atual = busca(*raiz, ch, &pai);
    if (atual) return false; // SEM REPETICAO
    NO* novo = (NO*) malloc(sizeof(NO));;
    novo->chave = ch;
    novo->esq = NULL;
    novo->dir = NULL;
    if (!pai) {
        *raiz = novo;
        return true;
    }
    if (pai->chave > ch) pai->esq = novo;
    else pai->dir = novo;
    return true;
}

// DELETE
// CASO 1: o elemento é folha -> FREE e AJUSTA PAI
// CASO 2: o elemento tem UM filho -> FREE e LIGA PAI COM FILHO
// CASO 3: o elemento possui ambos filhos
//   i) encontrar a menor chave à direita do elemento
//   ii) troca a chave do elemento pelo substituto
//   iii) excluir substituto pelo caso 1 ou 2 :)

// EX: Dada uma chave ch, exibir ancestrais
void ancestral (NO* pai, int ch) {
    if (p) {
        if (p->chave != ch) {
            if (p->chave > ch) ancestral (p->esq, ch);
            else ancestral (p->dir, ch);
            printf("%d", p->chave);
        }
    }
}

void arvoreParaLista (NO* p, NOL* *inicio) { // inicio = NULL;
    if (p) {
        arvoreParaLista(p->dir, inicio);
        // visitar
        NOL* novo = (NOL*) malloc(sizeof(NOL));
        novo->chave = p->chave;
        novo->prox = *inicio;
        *inicio = novo;
        arvoreParaLista(p->esq, inicio);
    }
} // algoritmo EM ORDEM fica EM ORDEM :o

NO* copia (NO* p) {
    if (!p) return NULL;
    NO* novo = (NO*) malloc(sizeof(NO));
    novo->chave = p->chave;
    novo->esq = copia(p->esq);
    novo->dir = copia(p->dir);
    return novo;
}

bool ehABB (NO* p, NO* *ant) { // ant inicializado como NULL. funciona por conta do algortimo EM ORDEM
    if (p) {
        bool ok = ehABB (p->esq, ant);
        if (!ok) return false;
        if (*ant) {
            if (p->chave <= (*ant)->chave ) return false;
        }
        ant = p;
        ok = ehABB(p->dir, ant);
        return ok;
    }
    return true;
}

int altura (NO* p) {
    if (!p) return 0;
    if (!p->esq && !p->dir) return 1; // folha
    int hE = altura (p->esq);
    int hD = altura (p->dir);
    if (hE > hD) return hE + 1; // retornar o maior + 1
    else return hD + 1;
}

void parenteses (NO* p) {
    if (p) {
        printf("%d", p->chave);
        if (p->esq || p->dir) {
            printf("(");
            parenteses(p->esq);
            printf(",");
            parenteses(p->dir);
            printf(")");
        }
    }
}

// EX1: retornar a menor chave em uma ABB
// ABB
int menor (NO* p) {
    if (!p) return -999; // ?
    while (p->esq) p = p->esq;
    return p->chave;
}
// NAO ABB
void menor (NO* p, int* resp) {
    if (p) {
        if (p->chave < *resp) *resp = p->chave;
        menor (p->esq, resp);
        menor (p->esq, resp);
    }
}

// MAPS ARVORES
#define MAX 100

typedef struct {
    int chave;
    bool existe;
} REG;

// main
REG A[MAX];
void inicializar () {
    int i; 
    for (i = 0; i < MAX; i++) A[i].existe = false;
}

void DinamicoEst (NO* p, int i, REG* A) {
    if (p) {
        A[i].chave = p->chave;
        A[i].existe = true;
        DinamicoEst(p->esq, 2*i, A);
        DinamicoEst(p->dir, 2*i+1, A);
    }
}

// exibir
void emOrdem (int i, REG* A) {
    if (i > 0 && i < MAX && A[i].existe) {
        emOrdem(2*i, A);
        printf("%d", A[i].chave);
        emOrdem(2*i+1, A);
    }
}

NO* acharIrmao (NO* raiz, NO* p) {
    NO* q = raiz;
    if (p == q) return NULL;
    while (q) {
        if (q->esq == p) return q->dir;
        if (q->dir == p) return q->esq;
        if (q->chave < p-> chave) q = q->dir; // ABB
        else q = q->esq; // ABB
        return NULL; // p inexistente
    }
}

// EX3: Arvore nao ordenada, para cada elemento com um so filho, criar o filho ausente com o valor de chave pai+1
void brotar (NO* p) {
    if (p) {
        brotar(p->esq);
        if ((p->esq && !p->dir) || !p->esq && p->dir) {
            NO* novo = malloc(sizeof(NO));
            novo->chave = p->chave + 1;
            novo->esq = NULL;
            novo->dir = NULL;
            if(p->esq) p->dir = novo;
            else p->esq = novo;
        }
        brotar(p->dir);
    }
}

// EX4: p1 e p2 existentes em ABB e nao descendentes, achar o primeiro ancestral em comum
NO* ancestralComum(NO* p1, NO* p2) {
    NO* p = raiz;
    while (p) {
        if ((p->chave > p1->chave) && (p->chave > p->chave)) {
            p = p->esq;
            continue;
        }
        if ((p->chave < p1->chave) && (p->chave < p->chave)) {
            p = p->dir;
            continue;
        }
        return (p);
    }
}

// DADA ABB achar prox numero
// 1. percurso em ordem com bool achou
// 2. ou percurso decrescente

// CRIAR ARVORE DUPLAMENTE LIGADA
// Verificar se a arvore é cheinha
// Verificar se a árvore é assimétrica, se tiver dois filhos return false