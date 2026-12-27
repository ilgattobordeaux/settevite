"""Passo 2: NumPy. Demonstração: corre isto e compara com a explicação em passo2_numpy.md."""
import time

import numpy as np

K = 100

# --- 1. Lista vs array ------------------------------------------------------
precos_lista = [130, 115, 105, 90]
precos = np.array(precos_lista)          # array: bloco contínuo de números, como um double[]

print("1. Array menos um número:")
print("   precos - K            =", precos - K)                 # subtrai a TODOS de uma vez
print("   np.maximum(precos-K,0) =", np.maximum(precos - K, 0))  # max elemento a elemento

# --- 2. Comparações dão arrays de True/False --------------------------------
print("\n2. Comparações:")
print("   precos > 110          =", precos > 110)
print("   quantos acima de 110  =", np.count_nonzero(precos > 110))

# --- 3. Números aleatórios --------------------------------------------------
rng = np.random.default_rng(42)           # gerador com seed fixa, como std::mt19937 gen(42)
n = 1_000_000
finais = rng.normal(100, 20, n)           # 1 milhão de preços finais "inventados" (modelo de brincar)
print("\n3. Primeiros 5 preços simulados:", np.round(finais[:5], 2))

# --- 4. Velocidade: ciclo for vs NumPy ---------------------------------------
t0 = time.perf_counter()
ganhos_for = []
for p in finais:                          # Python puro: 1 milhão de voltas interpretadas
    ganhos_for.append(max(p - K, 0))
t_for = time.perf_counter() - t0

t0 = time.perf_counter()
ganhos = np.maximum(finais - K, 0)        # NumPy: o ciclo corre em C, lá dentro
t_np = time.perf_counter() - t0

print(f"\n4. Ciclo for: {t_for*1000:.0f} ms | NumPy: {t_np*1000:.1f} ms "
      f"| NumPy é ~{t_for/t_np:.0f}x mais rápido")

# --- 5. Resumir um array ----------------------------------------------------
print("\n5. Ganho médio por bilhete:", round(ganhos.mean(), 4))
