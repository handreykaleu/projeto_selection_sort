"""Etapa 4: graficos do experimento.
Uso:  python3 grafico_experimento.py resultados.csv
Gera: tempo_vs_n_<entrada>.png      (tempo x n, todas as versoes no mesmo plano)
      razao_<entrada>.png           (tempo / f(n) x n; se a analise estiver certa, fica ~parado)
      ganho_total.txt               (quantas vezes a v6 e mais rapida que a v0)"""
import sys
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

F = {
    "v0": lambda n: 8*n*n + 12*n + 2,
    "v1": lambda n: 4*n*n + 9*n + 2,
    "v2": lambda n: 3*n*n + 10*n + 2,
    "v3": lambda n: 3*n*n + 10*n - 9,
    "v4": lambda n: (11*n*n + 42*n - 40) / 4,
    "v5": lambda n: (21*n*n + 100*n - 64) / 8,
    "v6": lambda n: (41*n*n + 232*n - 128) / 16,
    "vx1": lambda n: (7*n*n + 19*n - 18) / 2,
    "vx2": lambda n: (7*n*n + 21*n - 20) / 2,
}
ORDEM = ["v0", "v1", "v2", "v3", "v4", "v5", "v6", "vx1", "vx2"]

d = pd.read_csv(sys.argv[1] if len(sys.argv) > 1 else "resultados.csv")
linhas_ganho = []
for entrada, g in d.groupby("entrada"):
    fig1, ax1 = plt.subplots(figsize=(7.5, 4.8))
    fig2, ax2 = plt.subplots(figsize=(7.5, 4.8))
    for ver in ORDEM:
        s = g[g.versao == ver].sort_values("n")
        if s.empty:
            continue
        estilo = "--" if ver.startswith("vx") else "-"
        ax1.plot(s.n, s.mediana_ns / 1e6, estilo, marker="o", ms=3, label=ver)
        ax2.plot(s.n, s.mediana_ns / s.n.map(F[ver]), estilo, marker="o", ms=3, label=ver)
    ax1.set(xlabel="n", ylabel="tempo (ms, mediana de 5)", title=f"Tempo x n - entrada {entrada}")
    ax2.set(xlabel="n", ylabel="tempo / f(n)  (ns por primitiva)", title=f"Tempo / f(n) - entrada {entrada}")
    for ax in (ax1, ax2):
        ax.grid(alpha=.3); ax.legend(ncol=3, fontsize=8)
    fig1.tight_layout(); fig1.savefig(f"tempo_vs_n_{entrada}.png", dpi=150)
    fig2.tight_layout(); fig2.savefig(f"razao_{entrada}.png", dpi=150)

    # ganho total no maior n que v0 e v6 conseguiram rodar
    comum = set(g[g.versao == "v0"].n) & set(g[g.versao == "v6"].n)
    if comum:
        n = max(comum)
        t0 = float(g[(g.versao == "v0") & (g.n == n)].mediana_ns.iloc[0])
        t6 = float(g[(g.versao == "v6") & (g.n == n)].mediana_ns.iloc[0])
        linhas_ganho.append(f"{entrada}: n={n}  v0={t0/1e6:.2f} ms  v6={t6/1e6:.2f} ms  ganho={t0/t6:.2f}x"
                            f"  (teoria: f0/f6 = {F['v0'](n)/F['v6'](n):.2f}x)")
open("ganho_total.txt", "w").write("\n".join(linhas_ganho) + "\n")
print("\n".join(linhas_ganho))
