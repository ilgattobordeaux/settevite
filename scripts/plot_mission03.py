"""Gráficos da Missão 3: a curva de juros e o valor de hoje de 100 euros futuros.

Uso (na pasta principal do projeto):  python scripts/plot_mission03.py
"""
import csv
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

RESULTS = Path(__file__).resolve().parent.parent / "missions" / "03_curve" / "results"
MAX_YEARS = 60

years, rates = [], []
values = [100.0]                    # hoje (ano 0), 100 euros valem 100
with open(RESULTS / "curve.csv") as file:
    for row in csv.DictReader(file):
        if int(row["maturity"]) <= MAX_YEARS:
            years.append(int(row["maturity"]))
            rates.append(100 * float(row["spot_rate"]))     # em percentagem
            values.append(100 * float(row["discount"]))

# Dois gráficos lado a lado: 1 linha, 2 colunas.
fig, (left, right) = plt.subplots(1, 2, figsize=(11, 4.5))

left.plot(years, rates, color="#257de0", linewidth=2)
left.axvline(20, color="#666666", linewidth=1, linestyle="--")
left.text(21, 3.37, "After 20 years: extrapolated\ntowards a long-term 3.30%", color="#666666",
          fontsize=9, va="top")
left.set_ylim(3.0, 3.4)
left.set_title("Interest rate by maturity (%)", loc="left", color="#191919")
left.set_xlabel("Years", color="#666666")

right.plot([0] + years, values, color="#257de0", linewidth=2)   # somar listas junta-as
for t in [10, 30]:
    right.plot(t, values[t], "o", color="#257de0", markersize=8, markeredgecolor="white")
    right.annotate(f"in {t} years: €{values[t]:.0f}", (t, values[t]), xytext=(8, 8),
                   textcoords="offset points", color="#191919")
right.set_ylim(0, 105)
right.set_title("What €100 paid in the future is worth today (€)", loc="left", color="#191919")
right.set_xlabel("Years until payment", color="#666666")

for ax in [left, right]:
    ax.set_xlim(0, MAX_YEARS)
    ax.tick_params(colors="#666666")
    ax.grid(True, axis="y", color="#e6e6e6", linewidth=0.8)
    ax.set_axisbelow(True)
    for side in ["top", "right"]:
        ax.spines[side].set_visible(False)

fig.text(0.01, -0.03, "Source: EIOPA (https://eiopa.europa.eu/), euro risk-free curve without volatility "
         "adjustment, 30 Nov 2026. Own calculations, not endorsed by EIOPA.", color="#666666", fontsize=8)
fig.tight_layout()
output = RESULTS / "curve.png"
fig.savefig(output, dpi=200, bbox_inches="tight")
print(f"Gráfico gravado em {output}")
