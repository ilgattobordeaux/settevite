"""Plot the simulated price paths."""
import csv
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parent.parent
RESULTS = ROOT / "missions" / "02_gbm" / "results"

paths = {}
with open(RESULTS / "paths.csv") as file:
    for row in csv.DictReader(file):
        paths.setdefault(row["path"], []).append(float(row["price"]))

days, exact_mean, low, high = [], [], [], []
with open(RESULTS / "summary.csv") as file:
    for row in csv.DictReader(file):
        days.append(int(row["day"]))
        exact_mean.append(float(row["exact_mean"]))
        low.append(float(row["low90"]))
        high.append(float(row["high90"]))

fig, ax = plt.subplots(figsize=(9, 5.5))
for prices in paths.values():
    ax.plot(days, prices, color="#257de0", linewidth=0.7, alpha=0.22)
ax.plot(days, high, color="#191919", linewidth=1.5, linestyle="--")
ax.plot(days, low, color="#191919", linewidth=1.5, linestyle="--")
ax.plot(days, exact_mean, color="#191919", linewidth=2.5)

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
