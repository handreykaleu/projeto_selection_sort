# projeto_selection_sort

Projeto prático de Complexidade de Algoritmos (2026.2), tema 2: **Selection Sort**.

Grupo: Handrey Kaleu Matias Souza de Carvalho, Alex Dantas de Oliveira e Silva,
Rafael Luna de Souza e Francisco Serafim da Silva.

## Versão 0 (ponto de partida)

Código clássico fornecido no enunciado. Todas as refatorações são cumulativas
(v0 → v1 → … → v6) e todas as versões estão em C, em `selecao_versoes.c`.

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

| arquivo | para quê |
|---|---|
| `selecao_versoes.h/.c` | as versões v0–v6 (e vx1, vx2, experimentais), com o contador de primitivas |
| `teste_equivalencia.c` | Etapa 3: compara cada versão com a v0 (3.000 vetores aleatórios + casos de borda) |
| `contador.c` | Etapa 4: o contador de primitivas bate com a f(n) calculada à mão? |
| `experimento.c` | Etapa 4: tempos (8 tamanhos × 5 repetições, mediana), gera CSV |
| `grafico_theta.py` | Etapas 1 e 2: tabela c1·g(n) \| f(n) \| c2·g(n) e gráfico das três curvas |
| `grafico_experimento.py` | Etapa 4: tempo × n, tempo/f(n) × n e ganho total |
| `saida_teste.txt` | saída de `make teste` (equivalência + contador) |
| `O2/`, `O0/` | resultados do experimento compilado com `-O2` e com `-O0`: CSVs, gráficos e ganho total |
| `graficos_theta/` | gráficos da prova de Θ de cada versão (v0 a v6) |

## Requisitos

Linux ou WSL (Ubuntu) com `gcc` e `make`, e Python 3 com `matplotlib` e `pandas`.
No Ubuntu/WSL:

```bash
sudo apt install build-essential python3-matplotlib python3-pandas
```

## Como rodar

```bash
make teste            # equivalencia + contador (tem que terminar com APROVADO / TODOS OS CONTADORES BATEM)
make resultados.csv   # roda o experimento (alguns minutos por causa da v0 em n grande)
make graficos         # gera tempo_vs_n_*.png, razao_*.png e ganho_total.txt

python3 grafico_theta.py v0 8 9 1 6 12 13 20    # tabela + grafico de Theta (versao c1 c2 n...)
```

### Resultados das pastas `O2/` e `O0/`

O `Makefile` compila com `-O2`. Para repetir sem otimização:

```bash
make clean
make CFLAGS="-O0 -Wall" resultados.csv
make graficos
```

Em cada pasta, `resultados.csv` tem a mediana (ns) de cada versão, entrada e n;
`tabela_tempos_ms.csv` traz os mesmos tempos em ms, uma coluna por versão.

## Observações

* O contador só existe quando se compila com `-DCONTAR`. O experimento de tempo é compilado
  **sem** essa flag (senão o cronômetro mediria o contador).
* O contador cobra o pior caso (condição do `if` inteira, corpo do `if` sempre),
  por isso `cnt == f(n)` para qualquer entrada.
* As fórmulas de v4, v5 e v6 são exatas para n par, múltiplo de 4 e múltiplo de 8, respectivamente.
  Todos os tamanhos do experimento são múltiplos de 8.
* vx1 e vx2 são versões experimentais: não reduzem f(n) no pior caso e não entram nas 6 refatorações.
* O processador, a memória, o sistema e o compilador usados estão na Tabela 1 do relatório.
