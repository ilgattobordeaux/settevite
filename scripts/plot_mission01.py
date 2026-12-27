"""Gráfico da Missão 1: lê o CSV criado pelo programa em C++ e grava uma imagem PNG.

Uso (na pasta principal do projeto):  python scripts/plot_mission01.py

O Python aqui não simula nada: só desenha os números que o C++ calculou.
"""
import csv                          # import é parecido com #include
from pathlib import Path

import matplotlib
matplotlib.use("Agg")               # desenha para um ficheiro, sem abrir janela
import matplotlib.pyplot as plt     # "as plt" dá uma alcunha curta à biblioteca

# __file__ é o caminho deste script. Subindo duas pastas chegamos à raiz do projeto.
# Em Path, a / junta pedaços de caminho (não é uma divisão).
ROOT = Path(__file__).resolve().parent.parent
RESULTS = ROOT / "missions" / "01_pi" / "results"

# 1. Ler o CSV. [] é uma lista vazia, como um std::vector; append é o push_back.
ns = []
errors = []
theory = []
# "with" fecha o ficheiro sozinho no fim do bloco, como um destrutor em C++.
with open(RESULTS / "convergence.csv") as file:
    for row in csv.DictReader(file):        # cada linha chega como {"n": "100", "rmse": "0.16", ...}
        ns.append(float(row["n"]))          # o CSV só tem texto; float() converte para número
        errors.append(float(row["rmse"]))
        theory.append(float(row["theory"]))

# 2. Desenhar. fig é a imagem inteira; ax é a zona do gráfico lá dentro.
fig, ax = plt.subplots(figsize=(8, 5))
ax.plot(ns, theory, color="#666666", linewidth=2, label="Theory: σ/√N (slope −1/2)")
ax.plot(ns, errors, "o", color="#257de0", markersize=8,     # "o" = só pontos, sem linha
        markeredgecolor="white", label="Measured error (400 runs per N)")

# Escala log nos dois eixos: é isto que transforma a curva 1/sqrt(N) numa reta.
ax.set_xscale("log")
ax.set_yscale("log")

# 3. Texto e aspeto.
ax.set_title("100× more simulations, 10× less error", loc="left", fontsize=14, color="#191919")
ax.set_xlabel("Number of random points N", color="#666666")
ax.set_ylabel("Typical error in the estimate of π", color="#666666")
ax.tick_params(colors="#666666")
ax.grid(True, which="major", color="#e6e6e6", linewidth=0.8)
ax.set_axisbelow(True)
for side in ["top", "right"]:
    ax.spines[side].set_visible(False)
ax.legend(frameon=False, labelcolor="#191919")

# 4. Gravar.
output = RESULTS / "convergence.png"
fig.savefig(output, dpi=200, bbox_inches="tight")
print(f"Gráfico gravado em {output}")
