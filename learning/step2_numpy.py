"""Step 2: NumPy. Demo: run it and compare with the explanation in step2_numpy.md."""
import time

import numpy as np

K = 100

# --- 1. List vs array -------------------------------------------------------
price_list = [130, 115, 105, 90]
prices = np.array(price_list)            # array: contiguous block of numbers, like a double[]

print("1. Array minus a number:")
print("   prices - K            =", prices - K)                 # subtracts from ALL at once
print("   np.maximum(prices-K,0) =", np.maximum(prices - K, 0))  # element-wise max

# --- 2. Comparisons give True/False arrays ----------------------------------
print("\n2. Comparisons:")
print("   prices > 110          =", prices > 110)
print("   how many above 110    =", np.count_nonzero(prices > 110))

# --- 3. Random numbers ------------------------------------------------------
rng = np.random.default_rng(42)           # fixed seed, like std::mt19937 gen(42)
n = 1_000_000
finals = rng.normal(100, 20, n)           # 1 million made-up final prices (toy model)
print("\n3. First 5 simulated prices:", np.round(finals[:5], 2))

# --- 4. Speed: for loop vs NumPy --------------------------------------------
t0 = time.perf_counter()
gains_for = []
for p in finals:                          # pure Python: 1 million interpreted iterations
    gains_for.append(max(p - K, 0))
t_for = time.perf_counter() - t0

t0 = time.perf_counter()
gains = np.maximum(finals - K, 0)         # NumPy: the loop runs in C
t_np = time.perf_counter() - t0

print(f"\n4. for loop: {t_for*1000:.0f} ms | NumPy: {t_np*1000:.1f} ms "
      f"| NumPy is ~{t_for/t_np:.0f}x faster")

# --- 5. Summarising an array ------------------------------------------------
print("\n5. Mean gain per option:", round(gains.mean(), 4))
