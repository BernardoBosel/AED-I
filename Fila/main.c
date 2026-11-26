#include <stdio.h>
#include <stdlib.h>
#include "fila.h"

static int josephus(int n, int k) {
    fila *f = fila_criar();
    int x;

    for (int i = 1; i <= n; i++) {
        fila_enfileirar(f, i);
    }

    while (fila_tamanho(f) > 1) {
        for (int i = 0; i < k - 1; i++) {
            fila_desenfileirar(f, &x);
            fila_enfileirar(f, x);
        }
        fila_desenfileirar(f, &x);
        printf("eliminado: %d\n", x);
    }

    fila_desenfileirar(f, &x);
    fila_destruir(&f);
    return x;
}

static void atendimento(void) {
    fila *f = fila_criar();
    int senha;

    for (int s = 101; s <= 103; s++) {
        fila_enfileirar(f, s);
        printf("chegou a senha %d (na fila: %d)\n", s, fila_tamanho(f));
    }

    while (fila_desenfileirar(f, &senha)) {
        printf("atendendo senha %d (restam: %d)\n", senha, fila_tamanho(f));
    }

    fila_destruir(&f);
}

static void remover_pares(fila *f) {
    int n = fila_tamanho(f);
    int x;
    for (int i = 0; i < n; i++) {
        fila_desenfileirar(f, &x);
        if (x % 2 != 0) {
            fila_enfileirar(f, x);
        }
    }
}

int main(void) {
    int x;

    fila *f = fila_criar();
    if (f == NULL) {
        printf("erro: sem memoria\n");
        return 1;
    }

    printf("--- fila recem criada ---\n");
    printf("vazia? %s\n", fila_vazia(f) ? "sim" : "nao");
    printf("tamanho: %d\n", fila_tamanho(f));

    if (!fila_desenfileirar(f, &x)) {
        printf("desenfileirar em fila vazia retornou false (correto)\n");
    }
    if (!fila_frente(f, &x)) {
        printf("frente em fila vazia retornou false (correto)\n");
    }

    printf("\n--- enfileirar 10, 20, 30, 40 ---\n");
    fila_enfileirar(f, 10);
    fila_enfileirar(f, 20);
    fila_enfileirar(f, 30);
    fila_enfileirar(f, 40);
    fila_imprimir(f);
    printf("tamanho: %d\n", fila_tamanho(f));

    if (fila_frente(f, &x)) printf("frente = %d\n", x);
    if (fila_fim(f, &x)) printf("fim    = %d\n", x);

    printf("\n--- desenfileirar ---\n");
    if (fila_desenfileirar(f, &x)) {
        printf("saiu %d\n", x);
    }
    fila_imprimir(f);

    printf("\n--- buscar ---\n");
    printf("posicao do 40 a partir do inicio: %d\n", fila_buscar(f, 40));
    printf("posicao do 99 a partir do inicio: %d (nao existe)\n",
           fila_buscar(f, 99));

    printf("\n--- copiar ---\n");
    fila *copia = fila_copiar(f);
    printf("copia: ");
    fila_imprimir(copia);
    printf("sao iguais? %s\n", fila_iguais(f, copia) ? "sim" : "nao");

    fila_enfileirar(copia, 777);
    printf("apos enfileirar 777 na copia, sao iguais? %s\n",
           fila_iguais(f, copia) ? "sim" : "nao");

    printf("\n--- inverter ---\n");
    printf("antes : ");
    fila_imprimir(f);
    fila_inverter(f);
    printf("depois: ");
    fila_imprimir(f);

    printf("\n--- cheia ---\n");
    printf("cheia? %s\n", fila_cheia(f) ? "sim" : "nao");

    printf("\n--- esvaziar ---\n");
    fila_esvaziar(f);
    printf("vazia? %s\n", fila_vazia(f) ? "sim" : "nao");
    fila_enfileirar(f, 5);
    fila_imprimir(f);

    fila_destruir(&f);
    fila_destruir(&copia);
    printf("\napos destruir, f e %s\n", f == NULL ? "null" : "valido");

    printf("\n=== aplicacoes ===\n");

    printf("\n[atendimento]\n");
    atendimento();

    printf("\n[josephus n=7, k=3]\n");
    int vencedor = josephus(7, 3);
    printf("sobrevivente: %d\n", vencedor);

    printf("\n[remover pares]\n");
    fila *g = fila_criar();
    for (int i = 1; i <= 8; i++) fila_enfileirar(g, i);
    printf("antes : ");
    fila_imprimir(g);
    remover_pares(g);
    printf("depois: ");
    fila_imprimir(g);
    fila_destruir(&g);

    printf("\n[teste de circularidade]\n");
    fila *h = fila_criar();
    for (int i = 0; i < 150; i++) {
        fila_enfileirar(h, i);
        if (fila_tamanho(h) > 5) fila_desenfileirar(h, &x);
    }
    printf("fila apos 150 entradas e saidas: ");
    fila_imprimir(h);
    fila_destruir(&h);

    return 0;
}
