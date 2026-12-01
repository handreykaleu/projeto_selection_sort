/* Etapa 4b: medir o tempo de verdade.
 * Compilar:  gcc -O2 -o experimento experimento.c selecao_versoes.c      (SEM -DCONTAR)
 * Rodar:     ./experimento > resultados.csv
 *            ./experimento 1000 2000 4000 ... > resultados.csv   (tamanhos proprios)
 *
 * - gera a entrada FORA do cronometro e copia o vetor antes de cada repeticao
 * - 5 repeticoes por tamanho, guarda a MEDIANA
 * - tamanhos padrao: 8 valores, todos multiplos de 8 (as formulas f4, f5, f6 exigem isso)
 * - se a v0 ficar lenta demais, rode so as outras (ver variavel MAX_N_V0)           */
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "selecao_versoes.h"

#define REPS 5
#define MAX_N_V0 20000            /* v0 nao roda acima disso */

static unsigned long long estado = 1234567ULL;
static unsigned long long rnd(void) {
    estado ^= estado << 13; estado ^= estado >> 7; estado ^= estado << 17;
    return estado;
}

static long long agora_ns(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (long long)t.tv_sec * 1000000000LL + t.tv_nsec;
}

static int cmp_ll(const void *a, const void *b) {
    long long x = *(const long long *)a, y = *(const long long *)b;
    return (x > y) - (x < y);
}

int main(int argc, char **argv) {
    int padrao[] = { 1000, 2000, 4000, 6000, 8000, 12000, 16000, 20000 };
    int tam[64], nt = 0;
    if (argc > 1) { for (int i = 1; i < argc && nt < 64; i++) tam[nt++] = atoi(argv[i]); }
    else          { for (int i = 0; i < 8; i++) tam[nt++] = padrao[i]; }

    const char *entradas[2] = { "aleatorio", "decrescente" };
    volatile long long sink = 0;                  /* usa o resultado: o compilador nao apaga a ordenacao */

    printf("versao,entrada,n,mediana_ns\n");
    for (int e = 0; e < 2; e++) {
        for (int t = 0; t < nt; t++) {
            int n = tam[t];
            int *orig = malloc(n * sizeof(int));
            int *work = malloc(n * sizeof(int));
            for (int i = 0; i < n; i++)
                orig[i] = (e == 0) ? (int)(rnd() % 1000000ULL) : n - i;

            for (int k = 0; k < NVERSOES; k++) {
                if (k == 0 && n > MAX_N_V0) continue;
                long long tempos[REPS];
                for (int r = 0; r < REPS; r++) {
                    memcpy(work, orig, n * sizeof(int));      /* fora do cronometro */
                    long long t0 = agora_ns();
                    VERSOES[k](work, n);
                    long long t1 = agora_ns();
                    tempos[r] = t1 - t0;
                    sink += work[n / 2];
                }
                qsort(tempos, REPS, sizeof(long long), cmp_ll);
                printf("%s,%s,%d,%lld\n", NOMES[k], entradas[e], n, tempos[REPS / 2]);
                fflush(stdout);
            }
            free(orig); free(work);
        }
    }
    fprintf(stderr, "(checksum %lld)\n", (long long)sink);
    return 0;
}
