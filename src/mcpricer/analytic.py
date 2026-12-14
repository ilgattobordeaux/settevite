"""Fórmulas fechadas de Black-Scholes, usadas como referência para validar o MC."""
import numpy as np
from scipy.stats import norm


def _d1_d2(S0, K, r, sigma, T):
    d1 = (np.log(S0 / K) + (r + 0.5 * sigma**2) * T) / (sigma * np.sqrt(T))
    return d1, d1 - sigma * np.sqrt(T)


def bs_call(S0: float, K: float, r: float, sigma: float, T: float) -> float:
    d1, d2 = _d1_d2(S0, K, r, sigma, T)
    return float(S0 * norm.cdf(d1) - K * np.exp(-r * T) * norm.cdf(d2))


def bs_put(S0: float, K: float, r: float, sigma: float, T: float) -> float:
    d1, d2 = _d1_d2(S0, K, r, sigma, T)
    return float(K * np.exp(-r * T) * norm.cdf(-d2) - S0 * norm.cdf(-d1))
