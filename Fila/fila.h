#ifndef fila_h
#define fila_h

#include <stdbool.h>

typedef struct fila fila;


fila *fila_criar(void);

void fila_destruir(fila **f);

bool fila_vazia(fila *f);

bool fila_cheia(fila *f);

int fila_tamanho(fila *f);

bool fila_enfileirar(fila *f, int x);

bool fila_desenfileirar(fila *f, int *x);

bool fila_frente(fila *f, int *x);

bool fila_fim(fila *f, int *x);

void fila_esvaziar(fila *f);

void fila_imprimir(fila *f);

int fila_buscar(fila *f, int x);

fila *fila_copiar(fila *f);

bool fila_inverter(fila *f);

bool fila_iguais(fila *a, fila *b);

#endif
