// Ex 1 - quantidade de nos
int conta_nos(Arv *a) {
    if (a == NULL) return 0;
    return 1 + conta_nos(a->esq) + conta_nos(a->dir);
}

// Ex 2 - soma dos valores
int soma_nos(Arv *a) {
    if (a == NULL) return 0;
    return a->info + soma_nos(a->esq) + soma_nos(a->dir);
}

// Ex 3 - maior elemento
int maior_abb(Arv *a) {
    while (a->dir != NULL) a = a->dir;
    return a->info;
}
// versao para qualquer arvore binaria
int maior_geral(Arv *a) {
    if (a == NULL) return INT_MIN;
    int m  = a->info;
    int me = maior_geral(a->esq);
    int md = maior_geral(a->dir);
    if (me > m) m = me;
    if (md > m) m = md;
    return m;
}

// Ex 4 - altura (vazia = -1, so raiz = 0) 
int altura(Arv *a) {
    if (a == NULL) return -1;
    int he = altura(a->esq);
    int hd = altura(a->dir);
    return 1 + (he > hd ? he : hd);
}

// Ex 5 - nos com exatamente dois filhos
int conta_dois_filhos(Arv *a) {
    if (a == NULL) return 0;
    int eu = (a->esq != NULL && a->dir != NULL) ? 1 : 0;
    return eu + conta_dois_filhos(a->esq) + conta_dois_filhos(a->dir);
}

// Ex 6 - nos internos e folhas 
void conta_int_ext(Arv *a, int *internos, int *folhas) {
    if (a == NULL) return;
    if (a->esq == NULL && a->dir == NULL) (*folhas)++;
    else                                  (*internos)++;
    conta_int_ext(a->esq, internos, folhas);
    conta_int_ext(a->dir, internos, folhas);
}

void imprime_int_ext(Arv *a) {
    int internos = 0, folhas = 0;
    conta_int_ext(a, &internos, &folhas);
    printf("Internos: %d | Folhas: %d\n", internos, folhas);
}

// Ex 7 - existe caminho raiz->folha com soma == alvo?
int tem_caminho_soma(Arv *a, int alvo) {
    if (a == NULL) return 0;
    if (a->esq == NULL && a->dir == NULL) return a->info == alvo;
    int resto = alvo - a->info;
    return tem_caminho_soma(a->esq, resto) || tem_caminho_soma(a->dir, resto);
}

// Ex 8 - cheia: todo no tem 0 ou 2 filhos 
int eh_cheia(Arv *a) {
    if (a == NULL) return 1;
    if (a->esq == NULL && a->dir == NULL) return 1;
    if (a->esq == NULL || a->dir == NULL) return 0;
    return eh_cheia(a->esq) && eh_cheia(a->dir);
}

// Ex 9 - perfeita: n == 2^(h+1) - 1 <--- lembrar formula pra prova do Dias
int eh_perfeita(Arv *a) {
    int h = altura(a);
    int n = conta_nos(a);
    return n == (1 << (h + 1)) - 1;
}

// Ex 10 - completa: todo no tem indice (heap) < n
int completa_aux(Arv *a, int i, int n) {
    if (a == NULL) return 1;
    if (i >= n) return 0;
    return completa_aux(a->esq, 2 * i + 1, n) &&
           completa_aux(a->dir, 2 * i + 2, n);
}
int eh_completa(Arv *a) {
    return completa_aux(a, 0, conta_nos(a));
}

// Ex 11 - arvores identicas
int sao_identicas(Arv *a, Arv *b) {
    if (a == NULL && b == NULL) return 1;
    if (a == NULL || b == NULL) return 0;
    return a->info == b->info &&
           sao_identicas(a->esq, b->esq) &&
           sao_identicas(a->dir, b->dir);
}

// Ex 12 - soma por nivel
void soma_nivel_aux(Arv *a, int nivel, int *soma) {
    if (a == NULL) return;
    soma[nivel] += a->info;
    soma_nivel_aux(a->esq, nivel + 1, soma);
    soma_nivel_aux(a->dir, nivel + 1, soma);
}

void soma_por_nivel(Arv *a) {
    if (a == NULL) return;
    int h = altura(a);
    int *soma = (int*) calloc(h + 1, sizeof(int));
    soma_nivel_aux(a, 0, soma);
    for (int i = 0; i <= h; i++)
        printf("Nivel %d: %d\n", i, soma[i]);
    free(soma);
}

// Ex 13 - imprimir caminho da raiz ate o valor
void imprime_caminho_abb(Arv *a, int alvo) {
    if (a == NULL) return;
    int *caminho = (int*) malloc((altura(a) + 1) * sizeof(int));
    int prof = 0;
    Arv *p = a;
    while (p != NULL) {
        caminho[prof] = p->info;
        if (p->info == alvo) {
            for (int i = 0; i <= prof; i++) {
                printf("%d", caminho[i]);
                if (i < prof) printf(" -> ");
            }
            printf("\n");
            break;
        }
        p = (alvo < p->info) ? p->esq : p->dir;
        prof++;
    }
    free(caminho);
}
// Ex 14 - LCA (ancestral comum mais baixo)
Arv* lca_abb(Arv *a, int p, int q) {
    while (a != NULL) {
        if (p < a->info && q < a->info)      a = a->esq;
        else if (p > a->info && q > a->info) a = a->dir;
        else return a;
    }
    return NULL;
}
