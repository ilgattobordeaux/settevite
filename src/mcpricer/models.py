"""Modelos de dinâmica do subjacente."""
import numpy as np


def gbm_terminal(S0: float, r: float, sigma: float, T: float, n: int,
                 rng: np.random.Generator) -> np.ndarray:
    """Amostra exata de S_T sob GBM (medida neutra ao risco).

    Código original do Francisco (examples/call_mc.py), só movido para uma função.
    """
    Z = rng.standard_normal(n)
    return S0 * np.exp((r - 0.5 * sigma**2) * T + sigma * np.sqrt(T) * Z)
