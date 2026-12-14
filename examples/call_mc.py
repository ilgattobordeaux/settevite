"""Preço de uma call europeia por Monte Carlo, comparado com Black-Scholes."""
import numpy as np

from mcpricer.analytic import bs_call
from mcpricer.estimator import mc_estimate
from mcpricer.models import gbm_terminal
from mcpricer.payoffs import call_payoff

S0, K, r, sigma, T = 100, 100, 0.05, 0.2, 1.0
n = 1_000_000

rng = np.random.default_rng(42)
ST = gbm_terminal(S0, r, sigma, T, n, rng)
res = mc_estimate(np.exp(-r * T) * call_payoff(ST, K))
bs = bs_call(S0, K, r, sigma, T)

print(f"Preço MC: {res.price:.4f} ± {res.price - res.ci_low:.4f}  "
      f"IC 95% [{res.ci_low:.4f}, {res.ci_high:.4f}]")
print(f"Black-Scholes: {bs:.4f}  -> dentro do IC? {res.contains(bs)}")
