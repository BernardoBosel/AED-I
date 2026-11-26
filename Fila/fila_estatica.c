#include <stdio.h>
#include <stdlib.h>
#include "fila.h"

#define tam_max 100

struct fila {
    int dados[tam_max];
    int inicio;
    int tam;
};

fila *fila_criar(void) {
    fila *f = malloc(sizeof(fila));
    if (f == NULL) return NULL;
    f->inicio = 0;
    f->tam = 0;
    return f;
}

void fila_destruir(fila **f) {
    if (f == NULL || *f == NULL) return;
    free(*f);
    *f = NULL;
}

bool fila_vazia(fila *f) {
    return f == NULL || f->tam == 0;
}

bool fila_cheia(fila *f) {
    return f != NULL && f->tam == tam_max;
}

int fila_tamanho(fila *f) {
    if (f == NULL) return 0;
    return f->tam;
}

bool fila_enfileirar(fila *f, int x) {
    if (f == NULL || fila_cheia(f)) return false;
    int pos = (f->inicio + f->tam) % tam_max;
    f->dados[pos] = x;
    f->tam++;
    return true;
}

bool fila_desenfileirar(fila *f, int *x) {
    if (fila_vazia(f)) return false;
    if (x != NULL) *x = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % tam_max;
    f->tam--;
    return true;
}

bool fila_frente(fila *f, int *x) {
    if (fila_vazia(f) || x == NULL) return false;
    *x = f->dados[f->inicio];
    return true;
}

bool fila_fim(fila *f, int *x) {
    if (fila_vazia(f) || x == NULL) return false;
    *x = f->dados[(f->inicio + f->tam - 1) % tam_max];
    return true;
}

void fila_esvaziar(fila *f) {
    if (f == NULL) return;
    f->inicio = 0;
    f->tam = 0;
}

void fila_imprimir(fila *f) {
    if (f == NULL) {
        printf("(fila nula)\n");
        return;
    }
    printf("inicio -> ");
    for (int i = 0; i < f->tam; i++) {
        printf("%d ", f->dados[(f->inicio + i) % tam_max]);
    }
    printf("<- fim\n");
}

int fila_buscar(fila *f, int x) {
    if (fila_vazia(f)) return -1;
    for (int i = 0; i < f->tam; i++) {
        if (f->dados[(f->inicio + i) % tam_max] == x) return i;
    }
    return -1;
}

fila *fila_copiar(fila *f) {
    if (f == NULL) return NULL;
    fila *c = fila_criar();
    if (c == NULL) return NULL;
    for (int i = 0; i < f->tam; i++) {
        c->dados[i] = f->dados[(f->inicio + i) % tam_max];
    }
    c->inicio = 0;
    c->tam = f->tam;
    return c;
}

bool fila_inverter(fila *f) {
    if (f == NULL) return false;
    for (int i = 0, j = f->tam - 1; i < j; i++, j--) {
        int a = (f->inicio + i) % tam_max;
        int b = (f->inicio + j) % tam_max;
        int aux = f->dados[a];
        f->dados[a] = f->dados[b];
        f->dados[b] = aux;
    }
    return true;
}

bool fila_iguais(fila *a, fila *b) {
    if (a == NULL || b == NULL) return false;
    if (a->tam != b->tam) return false;
    for (int i = 0; i < a->tam; i++) {
        if (a->dados[(a->inicio + i) % tam_max] !=
            b->dados[(b->inicio + i) % tam_max]) {
            return false;
        }
    }
    return true;
}
