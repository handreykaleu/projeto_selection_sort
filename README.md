# projeto_selection_sort

Projeto prático de Complexidade de Algoritmos (2026.2), tema 2: **Selection Sort**.

Grupo: Handrey Kaleu Matias Souza de Carvalho, Alex Dantas de Oliveira e Silva,
Rafael Luna de Souza e Francisco Serafim da Silva.

## Versão 0 (ponto de partida)

```c
void selecao(int v[], int n) {
    for (int i = 0; i < n; i++) {
        int menor = i;
        for (int j = 0; j < n; j++) {
            if (j > i && v[j] < v[menor]) {
                menor = j;
            }
        }
        int aux = v[i];
        v[i] = v[menor];
        v[menor] = aux;
    }
}
```

## Arquivos

| arquivo | conteúdo |
|---|---|
| `selecao_versoes.h/.c` | versões v0 a v6 (e vx1, vx2, experimentais), com contador de primitivas |
| `teste_equivalencia.c` | compara cada versão com a v0 |
| `contador.c` | confere se o contador de primitivas bate com a f(n) |
| `experimento.c` | mede os tempos (8 tamanhos × 5 repetições, mediana) |
| `grafico_theta.py`, `grafico_experimento.py` | gráficos de Θ e do experimento |
| `O2/`, `O0/`, `graficos_theta/`, `saida_teste.txt` | resultados obtidos |

## Como rodar

Requisitos: Linux ou WSL com `gcc` e `make`, e Python 3 com `matplotlib` e `pandas`.

```bash
make teste            # equivalencia + contador
make resultados.csv   # experimento de tempo (-O2)
make graficos         # tempo x n, tempo/f(n) x n e ganho total

make clean && make CFLAGS="-O0 -Wall" resultados.csv   # experimento sem otimizacao (-O0)

python3 grafico_theta.py v0 8 9 1 6 12 13 20           # tabela e grafico de Theta (versao c1 c2 n...)
```
