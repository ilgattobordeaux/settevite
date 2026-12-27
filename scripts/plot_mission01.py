"""Plot the Monte Carlo error against N."""
import csv
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parent.parent
RESULTS = ROOT / "missions" / "01_pi" / "results"

ns = []
errors = []
theory = []
with open(RESULTS / "convergence.csv") as file:
    for row in csv.DictReader(file):
        ns.append(float(row["n"]))
        errors.append(float(row["rmse"]))
        theory.append(float(row["theory"]))

fig, ax = plt.subplots(figsize=(8, 5))
ax.plot(ns, theory, color="#666666", linewidth=2, label="Theory: σ/√N (slope −1/2)")
ax.plot(ns, errors, "o", color="#257de0", markersize=8,
        markeredgecolor="white", label="Measured error (400 runs per N)")

ax.set_xscale("log")
ax.set_yscale("log")

ax.set_title("100× more simulations, 10× less error", loc="left", fontsize=14, color="#191919")
ax.set_xlabel("Number of random points N", color="#666666")
ax.set_ylabel("Typical error in the estimate of π", color="#666666")
ax.tick_params(colors="#666666")
ax.grid(True, which="major", color="#e6e6e6", linewidth=0.8)
ax.set_axisbelow(True)
for side in ["top", "right"]:
    ax.spines[side].set_visible(False)
ax.legend(frameon=False, labelcolor="#191919")

output = RESULTS / "convergence.png"
fig.savefig(output, dpi=200, bbox_inches="tight")
print(f"Gráfico gravado em {output}")
