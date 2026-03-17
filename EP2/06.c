//--------------------------------------------------------------
// NOME: Giovane Giroldo da Silva
// NOME: Raul Brasil de Sousa
//--------------------------------------------------------------

#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>

// ######### ESCREVA SEU NROUSP AQUI
const char* nroUSP1() {
    return("17017650");
}

// ######### ESCREVA SEU NROUSP AQUI
const char* nroUSP2() {
    return("17015151");
}

// ######### ESCREVA O NRO DO SEU GRUPO AQUI
int grupo() {
	return 6;
}

// no da arvore
typedef struct estr {
    int chave;
    struct estr *esq;
    struct estr *dir;
} NO;


// no de lista ligada (caso queira usar alguma estrutura auxiliar)
typedef struct estrL {
    int chave;
    struct estrL *prox;
} NOL;

NO* RemoverNivelMaisExtenso(NO* raiz);

void deletaFolha (NO* p, NO* pai) {
    if (pai -> esq == p) {
        pai -> esq = NULL;
        free (p);
    }
    if (pai -> dir == p) {
        pai -> dir = NULL;
        free (p);
    }
}

void deletaFilho (NO* p, NO* pai) {
    if (pai -> esq == p) {
        if (p -> esq) {
            pai -> esq = p -> esq;
            free (p);
        }
        if (p -> dir) {
            pai -> esq = p -> dir;
            free (p);
        }
    }

    if (pai -> dir == p) {
        if (p -> esq) {
            pai -> dir = p -> esq;
            free (p);
        }
        if (p -> dir) {
            pai -> dir = p -> dir;
            free (p);
        }
    }
}

void delete (NO* p, NO* pai, int nivel, int maiorNivel) {
    if (p && nivel == maiorNivel) {
        if (!p -> esq && !p -> dir) {
            deletaFolha (p, pai);
            return;
        } 
        if ((p -> esq && !p -> dir) || (!p -> esq && p -> dir)) {
            deletaFilho (p, pai);
            return;
        }

        if (p -> esq && p -> dir) {
            NO* q = p -> dir;
            NO* ant = p;

            while (q  && q -> esq) {
                ant = q;
                q = q -> esq;   
            }

            p -> chave = q -> chave;
 
            if (!q -> dir) deletaFolha (q, ant);
            else deletaFilho (q, ant);
            return;
        }   
    }
    else if (p) {
        delete (p -> esq, p, nivel + 1, maiorNivel);
        delete (p -> dir, p, nivel + 1, maiorNivel);
    }
}

void criarLista (NOL* *inicio, NO* p, int nivel) {
    if (!p) return;
    int aux;
    if (!*inicio) {
        NOL* novo = (NOL*) malloc(sizeof(NOL));
        novo -> chave = 0;
        novo -> prox = NULL;
        *inicio = novo;
    }
    NOL* q = *inicio;
    NOL* ant = NULL;
    for (aux = 0; aux <= nivel; aux++) {
        if (!q) {
            NOL* novo = (NOL*) malloc(sizeof(NOL));
            novo -> chave = 0;
            novo -> prox = NULL;
            if (ant) ant -> prox = novo;
            ant = novo;
            q = novo -> prox;
        }
        else { 
            ant = q;
            q = q -> prox;
        }
    }
    (ant -> chave)++;

    criarLista (inicio, p -> esq, nivel+1);
    criarLista (inicio, p -> dir, nivel+1);
}

int maiorNivel (NOL* inicio) {
    NOL* p = inicio;
    int maior = -1;
    while (p) {
        if (p -> chave > maior) maior = p -> chave;
        p = p -> prox;
    }

    p = inicio;

    int maiorNivel = -1;
    while (p) {
        maiorNivel++;
        if (p->chave == maior) break;
        p = p->prox;
    }

    return maiorNivel;
}

int deletaRaizOuNao (NOL* inicio) {
    NOL* p = inicio;
    while (p) {
        if (p -> chave != 1) return 0;
        p = p -> prox;
    }
    return 1;
}
 
NO* RemoverNivelMaisExtenso(NO* raiz) {
    if (!raiz) return NULL;

    if (!raiz -> esq && !raiz -> dir) {
        free (raiz);
        return NULL;
    }

    NOL* inicio = NULL;
    criarLista(&inicio, raiz, 0);

    if (deletaRaizOuNao(inicio)) {
        if (!raiz -> esq && raiz -> dir) {
            NO* resp = raiz -> dir;
            free (raiz);
            return resp;
        }
        
        if (raiz -> esq && !raiz -> dir) {
            NO* resp = raiz -> esq;
            free (raiz);
            return resp;
        }
    }

    int maior = maiorNivel (inicio);

    delete (raiz, NULL, 0, maior);

    return raiz;
}