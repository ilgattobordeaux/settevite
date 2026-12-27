"""Tira a curva do euro dos ficheiros Excel da EIOPA e grava-a num CSV simples para o C++ ler.

Só é preciso correr isto para atualizar a curva. Os ficheiros vêm no zip mensal em
https://www.eiopa.europa.eu/tools-and-data/risk-free-interest-rate-term-structures_en

Uso:  python scripts/extract_eiopa_curve.py PASTA_DO_ZIP_EXTRAIDO 20261130

Além das taxas publicadas, calcula um fator de desconto de REFERÊNCIA por outro caminho:
a fórmula de Smith-Wilson, com os coeficientes que a EIOPA publica noutro ficheiro (Qb_SW).
O C++ não usa esta coluna nas contas, só para verificar as suas.
"""
import math
import sys
from pathlib import Path

import openpyxl

folder = Path(sys.argv[1])          # sys.argv é o argv do C++
date = sys.argv[2]                  # AAAAMMDD

# 1. Taxas publicadas: a coluna C é o euro, e a linha 11 é o prazo de 1 ano.
book = openpyxl.load_workbook(folder / f"EIOPA_RFR_{date}_Term_Structures.xlsx", data_only=True)
sheet = book["RFR_spot_no_VA"]
if sheet["C2"].value != "Euro" or int(sheet["B11"].value) != 1:
    sys.exit("O formato do ficheiro da EIOPA mudou: confirma as células à mão.")
rates = [float(sheet[f"C{row}"].value) for row in range(11, 161)]
omega = math.log(1 + float(sheet["C7"].value) / 100)    # taxa de muito longo prazo (UFR)
alpha = float(sheet["C8"].value)                        # velocidade de convergência para ela

# 2. Coeficientes de Smith-Wilson do euro: prazo na coluna C, coeficiente na D.
book = openpyxl.load_workbook(folder / f"EIOPA_RFR_{date}_Qb_SW.xlsx", data_only=True)
sheet = book["SW_Qb_no_VA"]
if sheet["D10"].value != "EUR":
    sys.exit("O formato do ficheiro da EIOPA mudou: confirma as células à mão.")
coefficients = [(int(sheet[f"C{row}"].value), float(sheet[f"D{row}"].value)) for row in range(11, 31)]


def reference_discount(t):          # def define uma função
    total = 1.0
    for u, qb in coefficients:
        low, high = min(t, u), max(t, u)
        total += qb * (alpha * low - math.exp(-alpha * high) * math.sinh(alpha * low))
    return math.exp(-omega * t) * total


output = Path(__file__).resolve().parent.parent / "missions/03_curve/data" / f"eiopa_eur_{date}.csv"
with open(output, "w") as file:
    file.write(f"# Euro risk-free spot curve without volatility adjustment, reference date {date}\n")
    file.write("# Source: EIOPA - European Insurance and Occupational Pensions Authority, https://eiopa.europa.eu/\n")
    file.write("# This document has been drafted using material downloaded from EIOPA website.\n")
    file.write("# EIOPA does not endorse this publication and in no way is liable for copyright or other\n")
    file.write("# intellectual property rights infringements nor for any damages caused to third-parties\n")
    file.write("# through this publication.\n")
    file.write("maturity,spot_rate,reference_discount\n")
    for year, rate in enumerate(rates, start=1):    # enumerate dá o índice e o valor
        file.write(f"{year},{rate:.5f},{reference_discount(year):.12f}\n")
print(f"Curva gravada em {output}")
