#ifndef SELECAO_VERSOES_H
#define SELECAO_VERSOES_H

/* Contador de primitivas.
 * Compile com -DCONTAR para ativar; sem a flag, C(k) vira "nada" e o
 * cronometro mede o codigo limpo.
 * O contador cobra o PIOR CASO da disciplina:
 *   - condicao do if inteira (sem curto-circuito de &&);
 *   - corpo do if sempre cobrado.
 * Por isso cnt == f(n) para qualquer entrada (nao depende dos dados). */
extern long long cnt;
#ifdef CONTAR
#define C(k) (cnt += (k))
#else
#define C(k) ((void)0)
#endif

typedef void (*sort_fn)(int v[], int n);

void v0(int v[], int n);   /* codigo classico                              */
void v1(int v[], int n);   /* laco interno comeca em i+1                   */
void v2(int v[], int n);   /* remove o teste redundante j > i &&           */
void v3(int v[], int n);   /* para na penultima posicao (limite hoisted)   */
void v4(int v[], int n);   /* desenrola o laco interno x2                  */
void v5(int v[], int n);   /* desenrola o laco interno x4                  */
void v6(int v[], int n);   /* desenrola o laco interno x8                  */

/* Versoes EXPERIMENTAIS (nao entram nas 6 refatoracoes: nao reduzem f no
 * pior caso; servem para a discussao "teoria x medicao"). */
void vx1(int v[], int n);  /* v3 + guarda o valor do menor + troca sem aux */
void vx2(int v[], int n);  /* vx1 + so troca se menor != i                 */

#define NVERSOES 9
extern sort_fn  VERSOES[NVERSOES];
extern const char *NOMES[NVERSOES];

#endif
