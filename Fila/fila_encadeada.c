#include <stdio.h>
#include <stdlib.h>
#include "fila.h"

typedef struct no {
    int dado;
    struct no *prox;
} no;

struct fila {
    no *inicio;
    no *fim;
    int tam;
};

fila *fila_criar(void) {
    fila *f = malloc(sizeof(fila));
    if (f == NULL) return NULL;
    f->inicio = NULL;
    f->fim = NULL;
    f->tam = 0;
    return f;
}

void fila_esvaziar(fila *f) {
    if (f == NULL) return;
    while (f->inicio != NULL) {
        no *aux = f->inicio;
        f->inicio = aux->prox;
        free(aux);
    }
    f->fim = NULL;
    f->tam = 0;
}

void fila_destruir(fila **f) {
    if (f == NULL || *f == NULL) return;
    fila_esvaziar(*f);
    free(*f);
    *f = NULL;
}

bool fila_vazia(fila *f) {
    return f == NULL || f->inicio == NULL;
}

bool fila_cheia(fila *f) {
    (void)f;
    return false;
}

int fila_tamanho(fila *f) {
    if (f == NULL) return 0;
    return f->tam;
}

bool fila_enfileirar(fila *f, int x) {
    if (f == NULL) return false;
    no *novo = malloc(sizeof(no));
    if (novo == NULL) return false;
    novo->dado = x;
    novo->prox = NULL;
    if (f->fim == NULL) {
        f->inicio = novo;
    } else {
        f->fim->prox = novo;
    }
    f->fim = novo;
    f->tam++;
    return true;
}

bool fila_desenfileirar(fila *f, int *x) {
    if (fila_vazia(f)) return false;
    no *aux = f->inicio;
    if (x != NULL) *x = aux->dado;
    f->inicio = aux->prox;
    if (f->inicio == NULL) f->fim = NULL;
    free(aux);
    f->tam--;
    return true;
}

bool fila_frente(fila *f, int *x) {
    if (fila_vazia(f) || x == NULL) return false;
    *x = f->inicio->dado;
    return true;
}

bool fila_fim(fila *f, int *x) {
    if (fila_vazia(f) || x == NULL) return false;
    *x = f->fim->dado;
    return true;
}

void fila_imprimir(fila *f) {
    if (f == NULL) {
        printf("(fila nula)\n");
        return;
    }
    printf("inicio -> ");
    for (no *aux = f->inicio; aux != NULL; aux = aux->prox) {
        printf("%d ", aux->dado);
    }
    printf("<- fim\n");
}

int fila_buscar(fila *f, int x) {
    if (f == NULL) return -1;
    int pos = 0;
    for (no *aux = f->inicio; aux != NULL; aux = aux->prox) {
        if (aux->dado == x) return pos;
        pos++;
    }
    return -1;
}

fila *fila_copiar(fila *f) {
    if (f == NULL) return NULL;
    fila *c = fila_criar();
    if (c == NULL) return NULL;
    for (no *aux = f->inicio; aux != NULL; aux = aux->prox) {
        if (!fila_enfileirar(c, aux->dado)) {
            fila_destruir(&c);
            return NULL;
        }
    }
    return c;
}

bool fila_inverter(fila *f) {
    if (f == NULL) return false;
    no *anterior = NULL;
    no *atual = f->inicio;
    while (atual != NULL) {
        no *proximo = atual->prox;
        atual->prox = anterior;
        anterior = atual;
        atual = proximo;
    }
    f->fim = f->inicio;
    f->inicio = anterior;
    return true;
}

bool fila_iguais(fila *a, fila *b) {
    if (a == NULL || b == NULL) return false;
    if (a->tam != b->tam) return false;
    no *x = a->inicio;
    no *y = b->inicio;
    while (x != NULL && y != NULL) {
        if (x->dado != y->dado) return false;
        x = x->prox;
        y = y->prox;
    }
    return true;
}
