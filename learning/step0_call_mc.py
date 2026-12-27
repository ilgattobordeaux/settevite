import numpy as np

# Option parameters
S0 = 100      # stock price today
K = 100       # strike
r = 0.05      # risk-free rate
sigma = 0.2   # volatility
T = 1.0       # maturity (years)
n = 1_000_000 # number of simulations

rng = np.random.default_rng(42)

# 1. Normal random numbers
Z = rng.standard_normal(n)

# 2. Stock price at maturity (GBM) and call payoff
ST = S0 * np.exp((r - 0.5 * sigma**2) * T + sigma * np.sqrt(T) * Z)
payoff = np.maximum(ST - K, 0)

# 3. Discounted mean + standard error
discount = np.exp(-r * T)
price = discount * payoff.mean()
error = discount * payoff.std(ddof=1) / np.sqrt(n)

print(f"MC price: {price:.4f} ± {1.96 * error:.4f}")
