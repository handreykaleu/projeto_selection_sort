/* Etapa 3: toda versao tem que dar a MESMA saida da v0.
 * Compilar:  gcc -O2 -o teste_equivalencia teste_equivalencia.c selecao_versoes.c
 * Rodar:     ./teste_equivalencia                                              */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "selecao_versoes.h"

static unsigned long long estado = 88172645463325252ULL;
static unsigned long long rnd(void) {            /* xorshift64 */
    estado ^= estado << 13; estado ^= estado >> 7; estado ^= estado << 17;
    return estado;
}

static long testes = 0, falhas = 0;

static void compara(const int *orig, int n, const char *descricao) {
    int *ref = malloc(n * sizeof(int));
    int *tmp = malloc(n * sizeof(int));
    memcpy(ref, orig, n * sizeof(int));
    v0(ref, n);                                   /* referencia */
    for (int k = 1; k < NVERSOES; k++) {
        memcpy(tmp, orig, n * sizeof(int));
        VERSOES[k](tmp, n);
        testes++;
        if (memcmp(ref, tmp, n * sizeof(int)) != 0) {
            falhas++;
            printf("FALHA: %s  versao=%s  n=%d\n", descricao, NOMES[k], n);
        }
    }
    free(ref); free(tmp);
}

int main(void) {
    int *a = malloc(4096 * sizeof(int));

    /* ---- casos de borda ---- */
    for (int n = 1; n <= 40; n++) {               /* cobre todos os restos dos desenrolamentos */
        for (int i = 0; i < n; i++) { a[i] = 7; }
        compara(a, n, "todos iguais");
        for (int i = 0; i < n; i++) { a[i] = i; }
        compara(a, n, "ja ordenado");
        for (int i = 0; i < n; i++) { a[i] = n - i; }
        compara(a, n, "ordem inversa");
        for (int i = 0; i < n; i++) { a[i] = -(i + 1); }
        compara(a, n, "negativos decrescentes");
        for (int i = 0; i < n; i++) { a[i] = (i % 2) ? INT_MAX : INT_MIN; }
        compara(a, n, "extremos de int");
        for (int i = 0; i < n; i++) { a[i] = (i % 3) - 1; }
        compara(a, n, "muitos repetidos (-1,0,1)");
        for (int i = 0; i < n; i++) { a[i] = (i + 1) % n; }
        compara(a, n, "rotacionado (pior p/ trocas)");
    }
    { int b[1] = { 42 }; compara(b, 1, "um elemento"); }

    /* ---- aleatorios ---- */
    for (int t = 0; t < 3000; t++) {
        int n = 1 + (int)(rnd() % 300);
        int modo = t % 4;
        for (int i = 0; i < n; i++) {
            long long x = (long long)(rnd() % 2000001ULL) - 1000000;      /* -1e6..1e6 */
            if (modo == 1) x = (long long)(rnd() % 5) - 2;                /* muitos repetidos */
            if (modo == 2) x = (long long)(rnd() % 1000);                 /* so positivos */
            if (modo == 3) x = -(long long)(rnd() % 1000);                /* so negativos */
            a[i] = (int)x;
        }
        compara(a, n, "aleatorio");
    }

    printf("%ld comparacoes (versao x entrada) feitas, %ld falhas.\n", testes, falhas);
    printf(falhas ? "RESULTADO: REPROVADO\n" : "RESULTADO: APROVADO - todas as versoes batem com a v0\n");
    free(a);
    return falhas ? 1 : 0;
}
