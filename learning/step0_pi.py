import numpy as np

n = 10_000_000       # total number of points
block = 1_000_000    # points per block (limits memory use)

rng = np.random.default_rng(42)

# 1. Count the points inside the quarter circle, block by block
inside = 0
for _ in range(n // block): # n // block is an integer
    pts = rng.random((block, 2))              # column 0 = x, column 1 = y
    inside += np.count_nonzero((pts**2).sum(axis=1) <= 1)

# 2. Estimate + standard error (p = fraction inside ~ Bernoulli(pi/4))
p = inside / n # / gives a number that need not be an integer
pi_est = 4 * p
error = 4 * np.sqrt(p * (1 - p) / n)

print(f"MC π: {pi_est:.5f} ± {1.96 * error:.5f}  (95% CI)")
print(f"True π: {np.pi:.5f}")
