"""Extract the euro curve from the monthly EIOPA Excel files into a small CSV.

Usage: python scripts/extract_eiopa_curve.py EXTRACTED_ZIP_DIR 20261130

Also writes reference discount factors, rebuilt from the Smith-Wilson coefficients that EIOPA
publishes separately (Qb_SW). The C++ code only uses them to check its own.
"""
import math
import sys
from pathlib import Path

import openpyxl

folder = Path(sys.argv[1])
date = sys.argv[2]

book = openpyxl.load_workbook(folder / f"EIOPA_RFR_{date}_Term_Structures.xlsx", data_only=True)
sheet = book["RFR_spot_no_VA"]
if sheet["C2"].value != "Euro" or int(sheet["B11"].value) != 1:
    sys.exit("O formato do ficheiro da EIOPA mudou: confirma as células à mão.")
rates = [float(sheet[f"C{row}"].value) for row in range(11, 161)]
omega = math.log(1 + float(sheet["C7"].value) / 100)  # ultimate forward rate
alpha = float(sheet["C8"].value)  # convergence speed

book = openpyxl.load_workbook(folder / f"EIOPA_RFR_{date}_Qb_SW.xlsx", data_only=True)
sheet = book["SW_Qb_no_VA"]
if sheet["D10"].value != "EUR":
    sys.exit("O formato do ficheiro da EIOPA mudou: confirma as células à mão.")
coefficients = [(int(sheet[f"C{row}"].value), float(sheet[f"D{row}"].value)) for row in range(11, 31)]


def reference_discount(t):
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
    for year, rate in enumerate(rates, start=1):
        file.write(f"{year},{rate:.5f},{reference_discount(year):.12f}\n")
print(f"Curva gravada em {output}")
