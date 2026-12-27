"""Gráfico da Missão 2: o leque de futuros possíveis de uma ação.

Uso (na pasta principal do projeto):  python scripts/plot_mission02.py

Tal como na Missão 1, o Python só desenha os números que o C++ calculou.
"""
import csv
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parent.parent
RESULTS = ROOT / "missions" / "02_gbm" / "results"

# 1. Ler as trajetórias. {} é um dicionário, como um std::map: aqui, número da trajetória -> preços.
paths = {}
with open(RESULTS / "paths.csv") as file:
    for row in csv.DictReader(file):
        # setdefault: se a chave ainda não existir, cria-a com uma lista vazia.
        paths.setdefault(row["path"], []).append(float(row["price"]))

# 2. Ler a média e a faixa de 90%.
days, exact_mean, low, high = [], [], [], []
with open(RESULTS / "summary.csv") as file:
    for row in csv.DictReader(file):
        days.append(int(row["day"]))
        exact_mean.append(float(row["exact_mean"]))
        low.append(float(row["low90"]))
        high.append(float(row["high90"]))

# 3. Desenhar. alpha é a transparência: onde passam muitas linhas, a cor fica mais forte.
fig, ax = plt.subplots(figsize=(9, 5.5))
for prices in paths.values():               # percorre só os valores, sem as chaves
    ax.plot(days, prices, color="#257de0", linewidth=0.7, alpha=0.22)
ax.plot(days, high, color="#191919", linewidth=1.5, linestyle="--")
ax.plot(days, low, color="#191919", linewidth=1.5, linestyle="--")
ax.plot(days, exact_mean, color="#191919", linewidth=2.5)

# 4. Escrever ao lado de cada linha o que ela é. [-1] é o último elemento, como .back() em C++.
for value, text in [(high[-1], f"95% end below {high[-1]:.0f}"),
                    (exact_mean[-1], f"Average: {exact_mean[-1]:.0f}"),
                    (low[-1], f"5% end below {low[-1]:.0f}")]:
    ax.annotate(text, (days[-1], value), xytext=(8, 0), textcoords="offset points",
                va="center", color="#191919", fontsize=10)

ax.set_title(f"{len(paths)} simulated futures for one stock", loc="left", fontsize=14,
             color="#191919", pad=24)
ax.text(0, 1.02, "Starts at 100. Assumes 5% yearly growth and 20% volatility.",
        transform=ax.transAxes, color="#666666", fontsize=10)
ax.set_xlabel("Trading days from today", color="#666666")
ax.set_ylabel("Price", color="#666666")
ax.set_xlim(0, days[-1])
ax.tick_params(colors="#666666")
ax.grid(True, axis="y", color="#e6e6e6", linewidth=0.8)
ax.set_axisbelow(True)
for side in ["top", "right"]:
    ax.spines[side].set_visible(False)

output = RESULTS / "paths.png"
fig.savefig(output, dpi=200, bbox_inches="tight")
print(f"Gráfico gravado em {output}")
