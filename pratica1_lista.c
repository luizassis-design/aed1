
#include <stdio.h>
#include <stdlib.h>

typedef struct lista {
    int info;
    struct lista* prox;
} Lista;

// QUESTÃO 1
int maiores(Lista* l, int n) {
    int cont = 0;
    Lista* p;

    for (p = l; p != NULL; p = p->prox) {
        if (p->info > n) {
            cont++;
        }
    }

    return cont;
}

// QUESTÃO 2
Lista* ultimo(Lista* l) {
    Lista* p;

    if (l == NULL)
        return NULL;

    for (p = l; p->prox != NULL; p = p->prox) {
    }

    return p;
}

// QUESTÃO 3
Lista* concatena(Lista* l1, Lista* l2) {
    Lista* p;

    if (l1 == NULL)
        return l2;

    for (p = l1; p->prox != NULL; p = p->prox) {
    }

    p->prox = l2;

    return l1;
}

// QUESTÃO 4
Lista* retira_n(Lista* l, int n) {
    Lista* p = l;
    Lista* ant = NULL;

    while (p != NULL) {
        if (p->info == n) {
            Lista* t = p;

            if (ant == NULL)
                l = p->prox;
            else
                ant->prox = p->prox;

            p = p->prox;
            free(t);
        } else {
            ant = p;
            p = p->prox;
        }
    }

    return l;
}
