// LISTAS LINEARES SEQUENCIAIS

// INCLUDES
#include <stdio.h>
#include <stdbool.h>

// DEFINES
#define MAX 300

// TYPEDEFS
typedef struct {
    int chave;
    // mais campos
} Registro;

typedef struct {
    Registro A[MAX];
    int nroElem; // precisa inicializar
} ListaSeq;

// FUNÇÕES

void inicializar(ListaSeq *l){
    l->nroElem = 0;
}

int tamanho(ListaSeq *l){
    return l->nroElem;
}

int busca(ListaSeq *l, int ch){ // retorna o índice ou -1 se não encontrar
    int i;
    for (i = 0; i < l->nroElem; i++){
        if (l->A[i].chave == ch) return i;
        //if (l->A[i].chave > ch) return -1; // Somente se ordenado por chave
    }
    return -1;
}

bool excluir(ListaSeq *l, int ch){ // BOOL para informar se algo foi excluído ou não
    int atual = busca(l, ch);
    if (atual == -1) return false;
    int i;
    for (i = atual+1; i < l->nroElem; i++){
        l->A[i-1] = l->A[i];
    }
    l->nroElem--;
    return true;
}
// Casos para verificar no excluir
// 1- Lista vazia
// 2- Lista inexistente
// 3- Exclusão no fim
// 4- Exclusão no meio
// 5- Exclusão no começo

bool anexar(ListaSeq *l, int ch){ // Anexa ao final, sem ordem
    if (l->nroElem == MAX) return false;
    if (busca(l, ch) != -1) return false;
    l->A[l->nroElem].chave = ch;
    l->nroElem++;
    return true;
}

bool inserirEm(ListaSeq *l, int ch, int atual) { // Pressupoe que há espaço
    int i;
    for (i = l->nroElem-1; i >= atual; i--){
        l->A[i+1] = l->A[i];
    }
    l->A[atual].chave = ch;
    l->nroElem++;
    return true;
}

void exibir(ListaSeq *l){
    int i;
    for (i = 0; i < l->nroElem; i++){
        printf("%i\n", l->A[i].chave);
    }
}

bool listasIguais(ListaSeq *l1, ListaSeq *l2){
    if (l1->nroElem != l2->nroElem) return false;
    int i;
    for(i = 0; i<l1->nroElem; i++) {
        if (l1->A[i].chave != l2->A[i].chave) return false;
    }
    return true;
}

int main() {
    Registro x;
    x.chave = 10;
    
    ListaSeq l;
    inicializar(&l);

    l.nroElem = 3;
    l.A[0].chave = 10;
    l.A[1].chave = 20;
    l.A[2].chave = 30;

    exibir(&l);

    return 0;
}