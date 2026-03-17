#include <stdio.h>
#include <stdbool.h>

#define MAX 300

typedef struct {
    int chave;
    // possíveis outros campos;
    int prox;
} Registro;

typedef struct {
    Registro A[MAX];
    int nroElem; // precisa inicializar
} ListaSeq;

typedef struct {
    Registro A[MAX];
    int inicio;
    int dispo;
} ListaLigEst;

// REFERENTES A LISTA LIGADA
void inicializarLigada (ListaLigEst *l) {
    l -> inicio = -1;
    l -> dispo = 0;
    int i;
    for (i = 0; i < MAX; i++) {
        l->A[i].prox = i + 1;
    }
    l->A[i].prox = -1; // i sempre terminará o for sendo = MAX-1 (último elemento do vetor)
}

void exibirLigada (ListaLigEst *l) {
    int i = l->inicio;
    while (i != -1) {
        printf("%d ", l->A[i].chave);
        i = l->A[i].prox;
    }
}

int buscaLigada (ListaLigEst *l, int ch, int *ant) {
    *ant = -1;
    int i = l->inicio;
    while (i != -1) {
        if (l->A[i].chave == ch) return i;
        if (l->A[i].chave > ch) return -1; // Para lista ordenada por chave
        *ant = i;
        i = l->A[i].prox;
    }
    return -1;
}

// REFERENTES A LISTA SEQUENCIAL
void inicializarSeq(ListaSeq *l){
    l->nroElem = 0;
}

void exibirSeq(ListaSeq *l){
    int i;
    for (i = 0; i < l->nroElem; i++){
        printf("%i ", l->A[i].chave);
    }
}

int buscaSeq(ListaSeq *l, int ch){ // retorna o índice ou -1 se não encontrar
    int i;
    for (i = 0; i < l->nroElem; i++){
        if (l->A[i].chave == ch) return i;
        //if (l->A[i].chave > ch) return -1; // Somente se ordenado por chave
    }
    return -1;
}

// EXERCÍCIO 1
// Troca a posição de uma chave ch com o próximo elemento em uma lista ligada FUNCIONANDO!
bool trocaPosicaoLigada (ListaLigEst *l, int ch) {
    int ant;
    int atual = buscaLigada(l, ch, &ant);
    if (atual == -1) return false;
    if (l->A[atual].prox == -1) return false;
    int temp;
    temp = l->A[atual].chave;
    l->A[atual].chave = l->A[l->A[atual].prox].chave;
    l->A[l->A[atual].prox].chave = temp;
    return true;
}
// Troca a posição de uma chave ch com o próximo elemento em uma lista sequencial FUNCIONANDO!
bool trocaPosicaoSequencial (ListaSeq *l, int ch) {
    int atual = buscaSeq(l, ch);
    if (atual == -1) return false;
    int temp = l->A[atual].chave;
    l->A[atual].chave = l->A[atual + 1].chave;
    l->A[atual + 1].chave = temp;
}

// EXERCÍCIO 2
bool verificarIgualLig (ListaLigEst *l1, ListaLigEst *l2) {
    int i1 = l1->inicio;
    int i2 = l2->inicio;
    while (i1 != -1) {
        if (i2 == -1) return false;
        if (l1->A[i1].chave != l2->A[i2].chave) return false;
        i1 = l1->A[i1].prox;
        i2 = l2->A[i2].prox;
    }
    if (i2 != -1) return false;
    return true;
}
// Verificar listas iguais sequencial já está no outro arquivo

// EXERCÍCIO 3
bool verificarIgualSeqLig (ListaSeq *l1, ListaLigEst *l2) {
    int i1;
    int i2 = l2->inicio;
    for (i1 = 0; i1 < l1->nroElem; i1++) {
        if (i2 == -1) return false;
        if (l1->A[i1].chave != l2->A[i2].chave) return false;
        i2 = l2->A[i2].prox;
    }
    if (i2 != -1) return false;
    return true;
}

// EXERCÍCIO 4
bool excluirChavesIguais (ListaLigEst *l, int ch) {
    int ant = -1;
    int prox;
    int i = l->inicio;
    if (i == -1) return false;
    while (i != -1) {
        prox = l->A[i].prox;
        if (l->A[i].chave == ch) {
            if (ant == -1) {
                l->inicio = l->A[i].prox;
                //devolver(l, i);
            }
            else {
                l->A[ant].prox = l->A[i].prox;
                //devolver(l, i);
            }
        } else ant = i;
        i = prox;
    }
    return true;
}

int main () {
    // ListaSeq ls;
    // ListaLigEst ll;

    // inicializarLigada(&ll);
    // inicializarSeq(&ls);

    // // Testando troca em lista lig
    // ll1.inicio = 0;
    // ll1.A[0].chave = 10;
    // ll1.A[0].prox = 1;
    // ll1.A[1].chave = 20;
    // ll1.A[1].prox = 2;
    // ll1.A[2].chave = 30;
    // ll1.A[2].prox = -1;

    // exibirLigada(&ll1);
    // printf("\n");

    // trocaPosicaoLigada(&ll1, 20);

    // exibirLigada(&ll1); 

    // Testando troca em lista seq

    // ls.nroElem = 3;
    // ls.A[0].chave = 10;
    // ls.A[1].chave = 20;
    // ls.A[2].chave = 30;

    // exibirSeq(&ls);
    // printf("\n");

    // trocaPosicaoSequencial(&ls, 20);

    // exibirSeq(&ls);

    // // TESTANDO SE SAO IGUAIS LISTAS LIGADAS
    // ListaLigEst ll1, ll2;

    // ll1.inicio = 0;
    // ll1.A[0].chave = 10;
    // ll1.A[0].prox = 1;
    // ll1.A[1].chave = 20;
    // ll1.A[1].prox = 2;
    // ll1.A[2].chave = 30;
    // ll1.A[2].prox = -1;

    // ll2.inicio = 0;
    // ll2.A[0].chave = 10;
    // ll2.A[0].prox = 1;
    // ll2.A[1].chave = 20;
    // ll2.A[1].prox = 2;
    // ll2.A[2].chave = 30;
    // ll2.A[2].prox = -1;


    // bool iguais = verificarIgualLig(&ll1, &ll2);
    // if (iguais) printf("true");
    // else printf("false");

    // // TESTANDO SE LISTAS DIFERENTES SAO IGUAIS (?? KKKK)
    // ListaSeq ls;
    // ListaLigEst ll;

    // ls.nroElem = 3;
    // ll.inicio = 0;

    // ls.A[0].chave = 10;
    // ls.A[1].chave = 20;
    // ls.A[2].chave = 30;

    // ll.A[0].chave = 10;
    // ll.A[0].prox = 1;
    // ll.A[1].chave = 20;
    // ll.A[1].prox = 2;
    // ll.A[2].chave = 30;
    // ll.A[2].prox = -1;

    // bool iguais = verificarIgualSeqLig(&ls, &ll);
    // if (iguais) printf("true");
    // else printf("false");

    // Testando excluir chaves iguais
    ListaLigEst l;
    l.inicio = 0;
    l.A[0].chave = 10;
    l.A[0].prox = 1;
    l.A[1].chave = 20;
    l.A[1].prox = 2;
    l.A[2].chave = 20;
    l.A[2].prox = 3;
    l.A[3].chave = 30;
    l.A[3].prox = -1;

    exibirLigada(&l);

    printf("\n");
    excluirChavesIguais(&l, 20);

    exibirLigada(&l);

    return 0;
}