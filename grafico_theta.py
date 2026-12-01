"""Etapa 1/2: tabela c1*g(n) | f(n) | c2*g(n) e grafico das tres curvas.

Uso:   python3 grafico_theta.py            (v0 com c1=8, c2=9)
       python3 grafico_theta.py v3 3 4     (versao, c1, c2)
       python3 grafico_theta.py v0 8 9 1 6 12 13 20   (+ valores de n da tabela)
Gera:  theta_<versao>.png  e imprime a tabela e o n0 encontrado."""
import sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

F = {  # f(n) de cada versao (pior caso). v4: n par; v5: n mult. de 4; v6: n mult. de 8
    "v0": lambda n: 8*n*n + 12*n + 2,
    "v1": lambda n: 4*n*n + 9*n + 2,
    "v2": lambda n: 3*n*n + 10*n + 2,
    "v3": lambda n: 3*n*n + 10*n - 9,
    "v4": lambda n: (11*n*n + 42*n - 40) / 4,
    "v5": lambda n: (21*n*n + 100*n - 64) / 8,
    "v6": lambda n: (41*n*n + 232*n - 128) / 16,
}
PASSO = {"v4": 2, "v5": 4, "v6": 8}   # n validos

def main():
    ver = sys.argv[1] if len(sys.argv) > 1 else "v0"
    c1 = float(sys.argv[2]) if len(sys.argv) > 2 else 8
    c2 = float(sys.argv[3]) if len(sys.argv) > 3 else 9
    ns = [int(x) for x in sys.argv[4:]] or [1, 6, 12, 13, 20]
    f, passo = F[ver], PASSO.get(ver, 1)
    g = lambda n: n * n

    print(f"{ver}:  c1={c1:g}  c2={c2:g}  g(n)=n^2")
    print(f"{'n':>5} | {'c1*g(n)':>12} | {'f(n)':>12} | {'c2*g(n)':>12} | sanduiche")
    for n in ns:
        a, b, c = c1 * g(n), f(n), c2 * g(n)
        ok = a <= b <= c
        lado = "" if ok else ("  (f < c1*g)" if b < a else "  (f > c2*g)")
        print(f"{n:>5} | {a:>12,.0f} | {b:>12,.0f} | {c:>12,.0f} | {'fecha' if ok else 'NAO fecha'}{lado}")

    # n0: menor n a partir do qual o sanduiche vale ate 100000 (n validos da versao)
    validos = range(passo, 100001, passo)
    falhas = [n for n in validos if not (c1 * g(n) <= f(n) <= c2 * g(n))]
    if not falhas:
        print(f"\nO sanduiche fecha para todo n valido testado -> n0 = {passo}")
    elif falhas[-1] >= 100000 - passo:
        print("\nO sanduiche NAO fecha (falha ate o fim do intervalo testado): troquem c1/c2")
    else:
        print(f"\nO sanduiche fecha para todo n >= {falhas[-1] + passo}  ->  n0 = {falhas[-1] + passo}")

    xs = list(range(passo, max(ns + [30]) + 1, passo))
    plt.figure(figsize=(7, 4.5))
    plt.plot(xs, [c1 * g(n) for n in xs], label=f"c1*g(n) = {c1:g}n^2")
    plt.plot(xs, [f(n) for n in xs], label=f"f(n) ({ver})", linewidth=2)
    plt.plot(xs, [c2 * g(n) for n in xs], label=f"c2*g(n) = {c2:g}n^2")
    plt.xlabel("n"); plt.ylabel("primitivas"); plt.legend(); plt.grid(alpha=.3)
    plt.title(f"Selection Sort {ver}: prova de Theta(n^2)")
    plt.tight_layout(); plt.savefig(f"theta_{ver}.png", dpi=150)
    print(f"grafico salvo em theta_{ver}.png")

main()
