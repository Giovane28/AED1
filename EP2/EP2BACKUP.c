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

    // Percorre tudo e acha o maior nível (Profundidade) // Achamos
    // Vetor de tamanho [profundidade] // Criamos
    // Percorrer novamente e atualizar o nível conforme desce, somando naquele índice os nós existentes no respectivo nívelel // ACHAMO
    // Percorrer vetor pra achar o maior nível (em elementos) // Achamos
    // Percorrer a árvore até aquele nível e deleta (COMO?????????????????)

    // DELETAR (usar ant == pai)
    // Caso 1: só tem a raiz (free e return NULL)
    // Caso 2: folha (pai -> dir OU pai -> esq = NULL)
    // Caso 3: Só 1 filho (pai -> dir -> dir OU pai -> dir -> esq OU pai -> esq -> dir OU pai -> esq -> esq)
    // Caso 4: 2 FILHOS 1 dir full esq. (substitui a cada descida (UI UI AI))
    // Caso 5: arvore vazia

    // CASO 6: RAÍZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ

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

int maiorNivel (NOL* inicio) { // p recebe inicio na chamada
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

    int maior = maiorNivel (inicio);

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

    delete (raiz, NULL, 0, maior);

    return raiz;
}


//---------------------------------------------------------
// mas nao entregue nada a partir deste ponto
//---------------------------------------------------------

void imprimePorNivel(NO* raiz) {
    if (!raiz) return;

    NO* fila[1000];  // fila simples (tamanho fixo)
    int ini = 0, fim = 0;

    fila[fim++] = raiz;

    while (ini < fim) {
        int nivel = fim - ini;  // quantos nós há neste nível

        for (int i = 0; i < nivel; i++) {
            NO* atual = fila[ini++];

            printf("%d ", atual->chave);

            if (atual->esq) fila[fim++] = atual->esq;
            if (atual->dir) fila[fim++] = atual->dir;
        }

        printf("\n"); // fim de um nível
    }
}

#include <stdbool.h>

NO* busca (NO* p, int ch, NO* *pai) {
    *pai = NULL;
    while (p) {
        if (p->chave == ch) return p;
        *pai = p;
        if (p->chave > ch) p = p->esq;
        else p = p->dir;
    }
    return NULL;
}

bool inserir (NO* *raiz, int ch) {
    NO* pai;
    NO* atual = busca (*raiz, ch, &pai);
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

// ------------------------------------------------------------
// FUNÇÕES PARA GERAR ARQUIVO DOT E EXECUTAR GRAPHVIZ
// ------------------------------------------------------------

void export_dot_rec(FILE* f, NO* p) {
    if (!p) return;
    fprintf(f, "n%d [label=\"%d\"];\n", p->chave, p->chave);
    if (p->esq) {
        fprintf(f, "n%d -> n%d;\n", p->chave, p->esq->chave);
        export_dot_rec(f, p->esq);
    }
    if (p->dir) {
        fprintf(f, "n%d -> n%d;\n", p->chave, p->dir->chave);
        export_dot_rec(f, p->dir);
    }
}

void export_dot(NO* raiz, const char* filename) {
    FILE* f = fopen(filename, "w");
    if (!f) return;
    fprintf(f, "digraph BST {\n  graph [rankdir=TB];\n  node [shape=circle];\n");
    export_dot_rec(f, raiz);
    fprintf(f, "}\n");
    fclose(f);
}

// ------------------------------------------------------------
// MAIN
// ------------------------------------------------------------

int main() {
    NO* raiz = NULL;

    inserir(&raiz, 1);
    inserir(&raiz, 2);
    inserir(&raiz, 3);
    inserir(&raiz, 4);
    inserir(&raiz, 5);
    // inserir(&raiz, 2);
    // inserir(&raiz, 4);
    // inserir(&raiz, 7);
    // inserir(&raiz, 10);
    // inserir(&raiz, 9);
    // inserir(&raiz, 14);
    // inserir(&raiz, 11);
    // inserir(&raiz, 15);
    // inserir(&raiz, 12);
    // inserir(&raiz, 13);
    // inserir(&raiz, 13);
    // inserir(&raiz, 6);
    // inserir(&raiz, 12);
    // inserir(&raiz, 20);
    // inserir(&raiz, 11);
    // inserir(&raiz, 13);
    // inserir(&raiz, 19);
    // inserir(&raiz, 21);

    // 1. Exporta antes da remoção
    export_dot(raiz, "antes.dot");
    system("dot -Tpng antes.dot -o antes.png");

    // 2. Remove o maior nível
    raiz = RemoverNivelMaisExtenso(raiz);

    // 3. Exporta depois da remoção
    export_dot(raiz, "depois.dot");
    system("dot -Tpng depois.dot -o depois.png");

    return 0;
}