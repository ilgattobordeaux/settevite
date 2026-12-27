"""Step 2, exercise. Rule: no `for` loops, only NumPy operations."""
import numpy as np

K = 100
premium = 10.45

rng = np.random.default_rng(42)
finals = rng.normal(100, 20, 1_000_000)   # 1 million final prices

# TODO(human) a): array with the gain in each scenario (as in step 1, but all at once)
gains = ...

# TODO(human) b): array with the profit in each scenario (gain - premium)
profits = ...

# TODO(human) c): mean profit (one number)
mean_profit = ...

# TODO(human) d): fraction of scenarios with profit > 0 (a number between 0 and 1)
#                hint: comparison + np.count_nonzero, divided by the total
profit_fraction = ...

print(f"Mean profit: {mean_profit:.4f}")
print(f"Fraction of scenarios with a profit: {profit_fraction:.4f}")
