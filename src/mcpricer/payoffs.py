"""Payoffs de opções."""
import numpy as np


def call_payoff(ST: np.ndarray, K: float) -> np.ndarray:
    """Payoff de uma call europeia. Código original do Francisco."""
    return np.maximum(ST - K, 0)
