#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct s { // Equivalente ao registro
    int chave;
    // Mais campos
    struct s* prox;
} NO;

typedef struct { // Como tem apenas um campo não precisaria dessa struct
    NO* inicio;
} ListaLigDin;

void inicializar (ListaLigDin* l) {
    l -> inicio = NULL;
}

void exibir (ListaLigDin* l) {
    NO* p = l -> inicio;
    while (p) { // p != NULL
        printf("%d", p -> chave);
        p = p -> prox;
    }
}

NO* busca (ListaLigDin* l, int ch, NO* *ant) {
    *ant = NULL;
    NO* p = l -> inicio;
    while (p) {
        if (p -> chave == ch) return p;
        if (p -> chave > ch) return NULL; // ORDENADA
        *ant = p;
        p = p -> prox;
    }
    return NULL;
}

NO* enesimo (ListaLigDin* l, int n) {
    int cont = 0;
    NO* p = l -> inicio;
    while (p) {
        cont++;
        if (cont == n) return p;
        p = p -> prox;
    }
}

bool excluir (ListaLigDin* l, int ch) {
    NO* ant;
    NO* atual = busca(l, ch, &ant);
    if (!atual) return false;
    if (!ant) l -> inicio = atual -> prox;
    else ant -> prox = atual -> prox;
    free(atual);
    return true;
}

bool inserir (ListaLigDin* l, int ch) {
    NO* ant;
    NO* atual = busca(l, ch, &ant);
    if (atual) return false; //se não pode repetir chave;
    NO* novo = (NO*) malloc(sizeof(NO));
    novo -> chave = ch;
    // possíveis outros campos
    if (!ant) {
        novo -> prox = l -> inicio;
        l -> inicio = novo;
    }
    else {
        novo -> prox = ant -> prox;
        ant -> prox = novo;
    }
    return true;
}

// EX1: ListaLigDin l e um elemento P garantidamente. Mova P para o inicio da lista
void moverParaInicio (ListaLigDin* l, NO* P){
    NO* ant = NULL;
    NO* x = l -> inicio;
    while(x) {
        if (x == P) break;
        ant = x;
        x = x -> prox;
    }
    if (!ant) return;
    ant -> prox = P -> prox;
    P -> prox = l -> inicio;
    l -> inicio = P;
}

// EX2: lista l e chave ch. Duplique o elemento ch1, inserindo a cópia no final da lista
void duplica (ListaLigDin* l, int ch) {
    NO* ant = NULL; 
    NO* atual = busca(l, ch, &ant);
    if (!atual) return;
    NO* copia = (NO*) malloc(sizeof(NO));
    copia -> chave = ch; // mais outros campos
    copia -> prox = NULL;
    
    // Achar o final
    NO* p = l -> inicio;
    while (p) {
        if (!p -> prox) break;
        else p = p -> prox;
    }
    p -> prox = copia;
}

void destruir (ListaLigDin* l) {
    NO* p = l -> inicio;
    while (p) {
        NO* aux = p -> prox;
        free(p);
        p = aux;
    }
    l -> inicio = NULL;
}

NO* criarListaN (int n) {
    NO* inicio = NULL;
    if (n < 1) return inicio;
    NO* ant = NULL;
    int i;
    for (i = 0; i <= n; i++) {
        NO* novo = (NO*) malloc(sizeof(NO));
        novo -> chave = i;
        novo -> prox = NULL;
        if (ant) ant -> prox = novo;
        else inicio = novo; // primeiro elemento
    }
    return inicio;
}

// NO* buscaa(ListaLigDin* l, int ch, NO* *ant) {
//     *ant = NULL;
//     NO* p = l -> inicio;
//     while(p) { // p!=null
//         if (p->chave == ch) return p;
//         if (p->chave > ch) return NULL; // ORDENADA
//         *ant = p;
//         p = p->prox;
//     }
//     return NULL;
// }

int main () {
    ListaLigDin l;
    inicializar(&l);

    return 0;
}
