"""Gráfico da Missão 4: o preço simulado a aproximar-se do preço exato.

Uso (na pasta principal do projeto):  python scripts/plot_mission04.py
"""
import csv
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

RESULTS = Path(__file__).resolve().parent.parent / "missions" / "04_call" / "results"

ns, prices, low, high = [], [], [], []
with open(RESULTS / "price.csv") as file:
    for row in csv.DictReader(file):
        ns.append(int(row["n"]))
        prices.append(float(row["price"]))
        low.append(float(row["ci_low"]))
        high.append(float(row["ci_high"]))
        exact = float(row["exact"])        # igual em todas as linhas

fig, ax = plt.subplots(figsize=(9, 5))
# fill_between pinta a zona entre duas linhas: aqui, a margem de erro.
ax.fill_between(ns, low, high, color="#257de0", alpha=0.2, linewidth=0, label="95% confidence interval")
ax.plot(ns, prices, color="#257de0", linewidth=2, label="Simulated price")
ax.axhline(exact, color="#191919", linewidth=1.5, linestyle="--", label=f"Exact price (Black-Scholes): {exact:.2f}")

ax.set_xscale("log")
ax.set_xlim(ns[0], ns[-1])
ax.set_title("The simulated option price closes in on the exact one", loc="left", fontsize=14,
             color="#191919", pad=24)
ax.text(0, 1.02, "One-year call, stock and strike at 100, 5% interest rate, 20% volatility.",
        transform=ax.transAxes, color="#666666", fontsize=10)
ax.set_xlabel("Number of simulated futures", color="#666666")
ax.set_ylabel("Option price", color="#666666")
ax.tick_params(colors="#666666")
ax.grid(True, axis="y", color="#e6e6e6", linewidth=0.8)
ax.set_axisbelow(True)
for side in ["top", "right"]:
    ax.spines[side].set_visible(False)
ax.legend(frameon=False, labelcolor="#191919", loc="upper right")

output = RESULTS / "price.png"
fig.savefig(output, dpi=200, bbox_inches="tight")
print(f"Gráfico gravado em {output}")
