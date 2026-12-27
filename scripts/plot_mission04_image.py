"""Imagem de apresentação: o código C++ em cima, os futuros que ele simulou em baixo.

Uso (na pasta principal do projeto):
    ./build/mission04_image
    python scripts/plot_mission04_image.py

O código mostrado é lido dos ficheiros .cpp, entre as marcas [imagem] e [/imagem].
Assim a imagem nunca mostra código diferente do que corre.
"""
import csv
import textwrap
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
from matplotlib.collections import LineCollection
from pygments.lexers import CppLexer
from pygments.token import Token

ROOT = Path(__file__).resolve().parent.parent
RESULTS = ROOT / "missions" / "04_call" / "results"
BACKGROUND, INK, MUTED = "#0d1117", "#f0f0f0", "#9c9c9c"
PAYS, EXPIRES = "#338ced", "#e76624"      # azul: a opção dá dinheiro; laranja: não dá
LOW, HIGH = 45, 205                       # preços visíveis
SNIPPETS = ["src/gbm.cpp", "missions/04_call/image.cpp"]


def read_snippet(name):
    """Devolve as linhas entre as marcas, sem a indentação que têm em comum."""
    text = (ROOT / name).read_text()
    inside = text.split("// [imagem]\n")[1].split("// [/imagem]")[0]
    return textwrap.dedent(inside.rstrip(" ")).rstrip("\n").split("\n")


def token_color(kind):
    if kind in Token.Keyword or kind in Token.Name.Builtin:
        return "#c39bf5"
    if kind in Token.Literal.Number:
        return "#f2b866"
    if kind in Token.Name.Function:
        return "#7cc4ff"
    if kind in Token.Operator or kind in Token.Punctuation:
        return MUTED
    return INK


plt.rcParams["text.hinting"] = "none"     # sem isto as letras do código desalinham-se

# 1. Ler os dados. paths é uma tabela: uma linha por futuro, uma coluna por dia.
paths = np.loadtxt(RESULTS / "image_paths.csv", delimiter=",")
low, high, count = np.loadtxt(RESULTS / "image_histogram.csv", delimiter=",", skiprows=1, unpack=True)
with open(RESULTS / "image_summary.csv") as file:
    strike = float(next(csv.DictReader(file))["strike"])

# 2. Formato vertical 4:5, o que ocupa mais ecrã no telemóvel.
WIDTH, HEIGHT = 10.8, 13.5                # polegadas; com dpi=200 dá 2160 x 2700 pixels
fig = plt.figure(figsize=(WIDTH, HEIGHT), facecolor=BACKGROUND)

# 3. O código, palavra a palavra, cada uma com a sua cor.
FONT = 17.5
char_width = FONT * 0.602 / 72 / WIDTH    # na DejaVu Sans Mono todas as letras têm esta largura
line_height = FONT * 1.55 / 72 / HEIGHT
y = 0.955
for name in SNIPPETS:
    fig.text(0.06, y, name, color=MUTED, fontsize=12.5, family="DejaVu Sans Mono")
    y -= line_height * 1.05
    for line in read_snippet(name):
        column = 0
        for kind, word in CppLexer().get_tokens(line):
            if word.strip():
                fig.text(0.06 + column * char_width, y, word, color=token_color(kind), fontsize=FONT,
                         family="DejaVu Sans Mono")
            column += len(word)
        y -= line_height
    y -= line_height * 0.6

# 4. Os futuros, e à direita onde eles acabam.
bottom, top = 0.06, y + line_height * 0.3
left = fig.add_axes([0.125, bottom, 0.615, top - bottom], facecolor=BACKGROUND)
right = fig.add_axes([0.75, bottom, 0.19, top - bottom], facecolor=BACKGROUND, sharey=left)

days = np.arange(paths.shape[1])          # shape é (nº de linhas, nº de colunas)
lines = [np.column_stack([days, path]) for path in paths]
colors = [PAYS if path[-1] > strike else EXPIRES for path in paths]
left.add_collection(LineCollection(lines, colors=colors, linewidths=0.5, alpha=0.15))
left.set_xlim(0, days[-1])
right.barh(low, count, height=(high - low) * 0.85, align="edge",
           color=[PAYS if start >= strike else EXPIRES for start in low])
right.set_xlim(0, count.max() * 1.05)

for ax in [left, right]:
    ax.set_ylim(LOW, HIGH)
    ax.axhline(strike, color=INK, linewidth=1.2, linestyle="--")
    ax.set_xticks([])
    ax.tick_params(left=False, labelleft=False)
    for spine in ax.spines.values():
        spine.set_visible(False)

# 5. Só o texto indispensável.
fig.text(0.125, 0.035, "today", color=MUTED, fontsize=14)
fig.text(0.74, 0.035, "in one year", color=MUTED, fontsize=14, ha="right")
left.text(-4, strike, "€100", color=INK, fontsize=15, ha="right", va="center")
right.text(count.max() * 1.05, 158, "option\npays", color=PAYS, fontsize=16, ha="right", va="center")
right.text(count.max() * 1.05, 60, "worth\nnothing", color=EXPIRES, fontsize=16, ha="right", va="center")

output = RESULTS / "image.png"
fig.savefig(output, dpi=200, facecolor=BACKGROUND)
print(f"Imagem gravada em {output}")
