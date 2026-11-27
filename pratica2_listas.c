
#include <stdio.h>
#include <stdlib.h>

// =====================================
// QUESTÃO 1 - LISTA DUPLAMENTE ENCADEADA
// =====================================

typedef struct no2 {
    int info;
    struct no2* ant;
    struct no2* prox;
} No2;

struct lista2 {
    No2* inicio;
};

typedef struct lista2 Lista2;

Lista2* lst2_cria(void) {
    Lista2* l = malloc(sizeof(Lista2));
    l->inicio = NULL;
    return l;
}

void lst2_libera(Lista2* l) {
    No2* p = l->inicio;

    while (p != NULL) {
        No2* t = p;
        p = p->prox;
        free(t);
    }

    free(l);
}

Lista2* lst2_insere(Lista2* l, int v) {
    No2* novo = malloc(sizeof(No2));

    novo->info = v;
    novo->ant = NULL;
    novo->prox = l->inicio;

    if (l->inicio != NULL)
        l->inicio->ant = novo;

    l->inicio = novo;

    return l;
}

Lista2* lst2_retira(Lista2* l, int v) {
    No2* p = l->inicio;

    while (p != NULL && p->info != v)
        p = p->prox;

    if (p == NULL)
        return l;

    if (p->ant != NULL)
        p->ant->prox = p->prox;
    else
        l->inicio = p->prox;

    if (p->prox != NULL)
        p->prox->ant = p->ant;

    free(p);
    return l;
}

int lst2_vazia(Lista2* l) {
    return l->inicio == NULL;
}

Lista2* lst2_busca(Lista2* l, int v) {
    No2* p = l->inicio;

    while (p != NULL) {
        if (p->info == v)
            return l;
        p = p->prox;
    }

    return NULL;
}

void lst2_imprime(Lista2* l) {
    No2* p;

    for (p = l->inicio; p != NULL; p = p->prox)
        printf("%d ", p->info);

    printf("\n");
}

// =====================================
// QUESTÃO 2 - LISTA CIRCULAR SIMPLES
// =====================================

typedef struct lista {
    int info;
    struct lista* prox;
} Lista;

void lcirc_imprime(Lista* l) {
    if (l == NULL)
        return;

    Lista* p = l;

    do {
        printf("%d ", p->info);
        p = p->prox;
    } while (p != l);

    printf("\n");
}

// =====================================
// QUESTÃO 3 - LISTA CIRCULAR DUPLA
// IMPRESSÃO EM ORDEM REVERSA
// =====================================

void l2circ_imprime_rev(Lista2* l) {
    if (l == NULL || l->inicio == NULL)
        return;

    No2* p = l->inicio->ant;
    No2* ultimo = p;

    do {
        printf("%d ", p->info);
        p = p->ant;
    } while (p != ultimo);

    printf("\n");
}

// =====================================
// QUESTÃO 4 - INSERIR E RETIRAR
// LISTA CIRCULAR DUPLAMENTE ENCADEADA
// =====================================

void l2circ_insere(Lista2* l, int v) {
    No2* novo = malloc(sizeof(No2));
    novo->info = v;

    if (l->inicio == NULL) {
        novo->prox = novo;
        novo->ant = novo;
        l->inicio = novo;
    } else {
        No2* ultimo = l->inicio->ant;

        novo->prox = l->inicio;
        novo->ant = ultimo;

        ultimo->prox = novo;
        l->inicio->ant = novo;
    }
}

void l2circ_retira(Lista2* l, int v) {
    if (l == NULL || l->inicio == NULL)
        return;

    No2* p = l->inicio;

    do {
        if (p->info == v) {
            if (p->prox == p) {
                l->inicio = NULL;
            } else {
                p->ant->prox = p->prox;
                p->prox->ant = p->ant;

                if (p == l->inicio)
                    l->inicio = p->prox;
            }

            free(p);
            return;
        }

        p = p->prox;
    } while (p != l->inicio);
}

// =====================================
// QUESTÃO 5 - FOLHA DE PAGAMENTO
// =====================================

typedef struct funcionario {
    char depto;
    int mat;
    char nome[81];
    float salario;
} Funcionario;

typedef struct nofunc {
    Funcionario info;
    struct nofunc* prox;
} NoFunc;

typedef struct {
    NoFunc* inicio;
} ListaFunc;

float lstfunc_folha_pagto(ListaFunc* l, char depto) {
    float total = 0;
    NoFunc* p;

    for (p = l->inicio; p != NULL; p = p->prox) {
        if (p->info.depto == depto)
            total += p->info.salario;
    }

    return total;
}

// =====================================
// QUESTÃO 6 - OBJETOS GEOMÉTRICOS
// =====================================

typedef struct {
    float b, h;
} Retangulo;

typedef struct {
    float b, h;
} Triangulo;

typedef struct {
    float r;
} Circulo;

typedef enum {
    RETANGULO,
    TRIANGULO,
    CIRCULO
} Tipo;

typedef struct listahet {
    Tipo tipo;

    union {
        Retangulo ret;
        Triangulo tri;
        Circulo circ;
    } figura;

    struct listahet* prox;
} ListaHet;

ListaHet* cria_ret(float b, float h) {
    ListaHet* p = malloc(sizeof(ListaHet));

    p->tipo = RETANGULO;
    p->figura.ret.b = b;
    p->figura.ret.h = h;
    p->prox = NULL;

    return p;
}

ListaHet* cria_tri(float b, float h) {
    ListaHet* p = malloc(sizeof(ListaHet));

    p->tipo = TRIANGULO;
    p->figura.tri.b = b;
    p->figura.tri.h = h;
    p->prox = NULL;

    return p;
}

ListaHet* cria_circ(float r) {
    ListaHet* p = malloc(sizeof(ListaHet));

    p->tipo = CIRCULO;
    p->figura.circ.r = r;
    p->prox = NULL;

    return p;
}

static float ret_area(Retangulo* r) {
    return r->b * r->h;
}

static float tri_area(Triangulo* t) {
    return (t->b * t->h) / 2;
}

static float circ_area(Circulo* c) {
    return 3.14159 * c->r * c->r;
}

static float area(ListaHet* p) {
    if (p->tipo == RETANGULO)
        return ret_area(&p->figura.ret);

    if (p->tipo == TRIANGULO)
        return tri_area(&p->figura.tri);

    return circ_area(&p->figura.circ);
}

float max_area(ListaHet* l) {
    if (l == NULL)
        return 0;

    float maior = area(l);
    ListaHet* p;

    for (p = l->prox; p != NULL; p = p->prox) {
        if (area(p) > maior)
            maior = area(p);
    }

    return maior;
}
