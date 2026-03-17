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
} NO;

typedef struct {
    NO* lin[MAXLIN]; // vetor de ponteiros de nó, guarda o inicio de cada linha, exemplo: lin[0] aponta para o primeiro da nao nulo da linha 0
    NO* col[MAXCOL]; // vetor de ponteiros de nó, guarda o inicio de cada coluna, exemplo: col[0] aponta para o primeiro da nao nulo da coluna 0
} LISTAS;

void inicializar (LISTAS* m) {
    int i;
    for (i = 0; i < MAXLIN; i++) {
        m->lin[i] = NULL;
    }
    for (i = 0; i < MAXCOL; i++) {
        m->col[i] = NULL;
    }
    // Se for quadrada:
    // for (i = 0; i < MAXLIN; i++) {
    //     m->lin[i] = NULL;
    //     m->col[i] = NULL;
    // }
}

NO* buscaij (LISTAS* m, int i, int j) {
    NO* p = m->lin[i]; // entra direto no comeco da linha i
    while (p) {
        if (p->c == j) return p;
        if (p->c > j) return NULL;
        p = p->proxC;
    }
    return NULL;
}

NO* buscaijAnteriores (LISTAS* m, int i, int j, NO* *esq, NO* *acima) {
    *esq = NULL;
    *acima = NULL;
    NO* p = m->lin[i];
    while (p) {
        if(p->c >= j) break; // >= para retornar o anterior para o INSERIR
        *esq = p;
        p = p->proxC;
    }
    p = m->col[j]; // preciso procurar de novo para achar o anterior da coluna
    while (p) {
        if(p->l >= i) break;
        *acima = p;
        p = p->proxL;
    }
    if (p->l != i || p->c != j) return NULL;
    else return p;
}

//   Atribuir  Existe
// a)   0        0
// b)   0       !=0
// c)  !=0       0
// d)  !=0      !=0
void atribuir(LISTAS* m, int j, int i, int valor) {
    NO* esq;
    NO* acima;
    NO* atual = buscaijAnteriores(m, i, j, &esq, &acima);
    if (valor == 0 && !atual) return; // a) nao tem nada e queremos inserir 0
    if (valor !=0 && atual) { // d) já tem algo e queremos apenas alterar o valor
        atual->info = valor;
        return;
    }
    if (valor == 0 && atual) { // b) EXCLUIR
        if (esq) esq->proxC = atual->proxC;
        else m->lin[i] = atual->proxC;
        if (acima) acima->proxL = atual->proxL;
        else m->col[j] = atual->proxL;
        free(atual);
        return;
    }
    if (valor !=0 && !atual) { // c) INSERIR
        NO* novo = (NO*) malloc(sizeof(NO));
        novo->info = valor;
        novo->l = i;
        novo->c = j;
        if (esq) {
            novo->proxC = esq->proxC;
            esq->proxC = novo;
        } else {
            novo->proxC = m->lin[i];
            m->lin[i] = novo;
        }
        if (acima) {
            novo->proxL = acima->proxL;
            acima->proxL = novo;
        } else {
            novo->proxL = m->col[j];
            m->col[j] = novo;
        }
    }
}


// EX 1: Quantos zeros existem na linha?
int contaZerosI (LISTAS* m, int i) {
    int nNOS = 0;
    NO* p = m->lin[i];
    while (p) {
        nNOS++;
        p = p->proxC;
    }
    return MAXCOL - nNOS;
}

// EX 2: exibir matriz (sem zeros)
void exibir (LISTAS* m) {
    int i;
    for (i = 0; i < MAXLIN; i++) {
        NO* p = m->lin[i];
        while (p) {
            printf ("%d", p->info);
            p = p->proxC;
        }
    }
}

// EX 5
void exibirDiagPrincipal (LISTAS* m) {
    int i;
    for (i = 0; i < MAXLIN; i++) {
        NO* p = m->lin[i];
        while (p) {
            if (p->l == i && p->c == i) {
                printf("%d ", p->info);
                break;
            }
            if (p->c > i) {
                printf("0 ");
                break;
            }
            p = p->proxC;
        }
        if (!p) printf("0");
    }
}

// EX 4: zerar a diagonal principal
void zerarDiagPrincipal (LISTAS* m) {
    int i;
    for (i = 0; i < MAXLIN; i++) {
        NO* ant = NULL;
        NO* p = m->lin[i];
        while (p) {
            if (p->l == i && p->c == i) {
                if (ant) ant->proxC = p->proxC;
                else m->lin[i] = p->proxC;
                free(p);
                break;
            }
            if (p->c > i) break;
            ant = p;
            p = p->proxC;
        }
    }
}

// EX 5: zerar coluna j
void zerarColunaJ (LISTAS* m, int j) {
    int i;
    for (i = 0; i < MAXLIN; i++) {
        NO* ant = NULL;
        NO* p = m->lin[i];
        while (p) {
            if (p->c == j) {
                if (ant) ant->proxC = p->proxC;
                else m->lin[i] = p->proxC;
                free(p);
                break;
            }
            if (p->c > j) break;
            ant = p;
            p = p->proxC;
        }
    }
    m->col[j] = NULL;
}

// EX 6: dada uma linha i garantidamente zerada, preencher com um valor constante k;
void preencherLinhaIcomK (LISTAS* m, int i, int k) {
    NO* esq = NULL;
    NO* acima = NULL;
    int j;
    for (j = 0; j < MAXCOL; j++) {
        buscaijAnteriores(m, i, j, &esq, &acima); // Não guardo o retorno, apenas chamo para ter o *acima
        NO* novo = (NO*) malloc(sizeof(NO));
        novo->info = k;
        novo->l = i;
        novo->c = j;
        if (esq) esq->proxC = novo;
        else m->lin[i] = novo;
        novo->proxC = NULL;
        if (acima) {
            novo->proxL = acima->proxL;
            acima->proxL = novo;
        }
        else {
            novo->proxL = m->col[j];
            m->col[j] = novo;
        }
    }
}

// EX 7:  para todas ocorrências de um valor k>0 incrementar o valor do elemento na coluna seguinte SE for > 0 esse elemento;
void incremProx (LISTAS* m, int k) {
    int j;
    for (j = 0; j < MAXCOL; j++) {
        NO* p = m->col[j];
        while (p) {
            if(p->info == k) {
                if(p->proxC && p->proxC->c == p->c + 1) {
                    p->proxC->info++;
                }
            }
            p = p->proxL;
        }
    }
}