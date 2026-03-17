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
    int inicio;
    int dispo;
} ListaLigEst;

void inicializar (ListaLigEst *l) {
    l -> inicio = -1;
    l -> dispo = 0;
    int i;
    for (i = 0; i < MAX; i++) {
        l->A[i].prox = i + 1;
    }
    l->A[i].prox = -1; // i sempre terminará o for sendo = MAX-1 (último elemento do vetor)
}

void exibir (ListaLigEst *l) {
    int i = l->inicio;
    while (i != -1) {
        printf("%d", l->A[i].chave);
        i = l->A[i].prox;
    }
}

int ultimo (ListaLigEst *l) {
    int i = l->inicio;
    while (i != -1) {
        if (l->A[i].prox == -1) return i;
        i = l->A[i].prox;
    }
    return -1;
}

int busca (ListaLigEst *l, int ch, int *ant) {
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

// EXCLUIR
void devolver (ListaLigEst *l, int i) {
    l->A[i].prox = l->dispo; // Coloca o chave excluído como primeiro na lista de disponíveis
    l->dispo = i; // Coloca o dispo começando nessa chave
}

bool excluir (ListaLigEst *l, int ch) {
    int ant = -1;
    int atual = busca(l, ch, &ant); // Chave a ser excluído
    if (atual == -1) return false; // Chave inexistente
    if (ant > -1) l->A[ant].prox = l->A[atual].prox;
    else l->inicio = l->A[atual].prox; // Se ant == -1 significa que é o primeiro da lista
    devolver(l, atual);
    return true;
}

// INSERIR
int obter (ListaLigEst *l) { // Pega o primeiro da lista de disponíveis
    int resp = l->dispo;
    if (resp > -1) l->dispo = l->A[l->dispo].prox; // Tira da lista de disponíveis
    return resp; // Retorna o índice disponível
}

bool inserir (ListaLigEst *l, int ch) {
    int ant;
    int atual = busca(l, ch, &ant);
    if (atual > -1) return false; // A chave não pode já existir
    int novo = obter(l);
    if (novo == -1) return false; // Se o vetor já estiver cheio
    l->A[novo].chave = ch;
    if (ant > -1) {
        l->A[novo].prox = l->A[ant].prox;
        l->A[ant].prox = novo;
    }
    else {
        l->A[novo].prox = l->inicio;
        l->inicio = novo;
    }
    return true;
}

int main () {
    ListaLigEst l;
    incializar(&l);

    return 0;
}
