/* Etapa 4a: o contador de primitivas bate com a f(n) calculada a mao?
 * Compilar:  gcc -O2 -DCONTAR -o contador contador.c selecao_versoes.c
 * Rodar:     ./contador                                                       */
#include <stdio.h>
#include <stdlib.h>
#include "selecao_versoes.h"

/* f(n) de cada versao (pior caso da disciplina). Os numeradores sao inteiros;
 * a divisao e exata nos tamanhos validos (ver "n valido" abaixo). */
static long long f_formula(int k, long long n) {
    switch (k) {
        case 0: return 8*n*n + 12*n + 2;
        case 1: return 4*n*n + 9*n + 2;
        case 2: return 3*n*n + 10*n + 2;
        case 3: return 3*n*n + 10*n - 9;
        case 4: return (11*n*n + 42*n - 40) / 4;      /* n par            */
        case 5: return (21*n*n + 100*n - 64) / 8;     /* n multiplo de 4  */
        case 6: return (41*n*n + 232*n - 128) / 16;   /* n multiplo de 8  */
        case 7: return (7*n*n + 19*n - 18) / 2;
        case 8: return (7*n*n + 21*n - 20) / 2;
    }
    return -1;
}

static int n_valido(int k, int n) {
    if (k == 4) return n % 2 == 0;
    if (k == 5) return n % 4 == 0;
    if (k == 6) return n % 8 == 0;
    return 1;
}

int main(void) {
    int tamanhos[] = { 1, 2, 3, 4, 5, 7, 8, 16, 24, 40, 64, 100, 128, 1000 };
    int nt = sizeof(tamanhos) / sizeof(tamanhos[0]);
    int ok = 1;

    printf("%-5s %8s %16s %16s  %s\n", "vers", "n", "contador", "f(n)", "bate?");
    for (int k = 0; k < NVERSOES; k++) {
        for (int t = 0; t < nt; t++) {
            int n = tamanhos[t];
            if (!n_valido(k, n)) continue;
            int *v = malloc(n * sizeof(int));
            for (int i = 0; i < n; i++) v[i] = n - i;       /* decrescente */
            cnt = 0;
            VERSOES[k](v, n);
            long long esperado = f_formula(k, n);
            int bate = (cnt == esperado);
            if (!bate) ok = 0;
            printf("%-5s %8d %16lld %16lld  %s\n", NOMES[k], n, cnt, esperado, bate ? "OK" : "DIFERENTE");
            free(v);
        }
    }

    /* f(1000) de cada versao e economia em relacao a anterior */
    printf("\nEvolucao em n = 1000\n%-5s %14s %14s\n", "vers", "f(1000)", "economia");
    long long ant = 0;
    for (int k = 0; k <= 6; k++) {
        long long f = f_formula(k, 1000);
        if (k == 0) printf("%-5s %14lld %14s\n", NOMES[k], f, "-");
        else        printf("%-5s %14lld %14lld\n", NOMES[k], f, ant - f);
        ant = f;
    }
    printf("\n%s\n", ok ? "TODOS OS CONTADORES BATEM COM A f(n)" : "HA DIVERGENCIA: revisem a contagem");
    return ok ? 0 : 1;
}
