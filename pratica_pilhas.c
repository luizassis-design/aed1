
#include <stdio.h>
#include <stdlib.h>

// =================================
// QUESTÃO 1 - A) PILHA COM VETOR
// =================================

#define CAPACIDADE 5

typedef struct {
    float *dados;
    int topo;
    int capacidade;
} PilhaVetor;

PilhaVetor* pilha_cria_vetor(void) {
    PilhaVetor* p = malloc(sizeof(PilhaVetor));

    p->dados = malloc(CAPACIDADE * sizeof(float));
    p->topo = -1;
    p->capacidade = CAPACIDADE;

    return p;
}

void push_vetor(PilhaVetor* p, float v) {
    if (p->topo == p->capacidade - 1) {
        p->capacidade *= 2;
        p->dados = realloc(
            p->dados, p->capacidade * sizeof(float)
        );
    }

    p->dados[++p->topo] = v;
}

float pop_vetor(PilhaVetor* p) {
    if (p->topo == -1)
        return 0;

    return p->dados[p->topo--];
}

int vazia_vetor(PilhaVetor* p) {
    return p->topo == -1;
}

void libera_vetor(PilhaVetor* p) {
    free(p->dados);
    free(p);
}

// =================================
// QUESTÃO 1 - B) PILHA COM LISTA
// =================================

typedef struct no {
    float valor;
    struct no* prox;
} No;

typedef struct {
    No* topo;
} PilhaLista;

PilhaLista* pilha_cria_lista(void) {
    PilhaLista* p = malloc(sizeof(PilhaLista));
    p->topo = NULL;
    return p;
}

void push_lista(PilhaLista* p, float v) {
    No* novo = malloc(sizeof(No));

    novo->valor = v;
    novo->prox = p->topo;
    p->topo = novo;
}

float pop_lista(PilhaLista* p) {
    if (p->topo == NULL)
        return 0;

    No* t = p->topo;
    float v = t->valor;

    p->topo = t->prox;
    free(t);

    return v;
}

int vazia_lista(PilhaLista* p) {
    return p->topo == NULL;
}

void libera_lista(PilhaLista* p) {
    while (!vazia_lista(p))
        pop_lista(p);

    free(p);
}

// =================================
// QUESTÃO 2 - A) FUNÇÃO TOPO
// =================================

float topo(PilhaLista* p) {
    if (vazia_lista(p))
        return 0;

    float v = pop_lista(p);
    push_lista(p, v);

    return v;
}

// =================================
// QUESTÃO 2 - B) CONCATENAR PILHAS
// =================================

void concatena_pilhas(PilhaLista* p1, PilhaLista* p2) {
    while (!vazia_lista(p2)) {
        float v = pop_lista(p2);
        push_lista(p1, v);
    }
}

// =================================
// MAIN PARA TESTAR
// =================================

int main(void) {
    PilhaLista* p1 = pilha_cria_lista();
    PilhaLista* p2 = pilha_cria_lista();

    push_lista(p1, 10);
    push_lista(p1, 20);

    push_lista(p2, 30);
    push_lista(p2, 40);

    printf("Topo da pilha 1: %.1f\n", topo(p1));

    concatena_pilhas(p1, p2);

    printf("Topo depois da concatenacao: %.1f\n", topo(p1));

    libera_lista(p1);
    libera_lista(p2);

    return 0;
}
