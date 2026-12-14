"""Estimador Monte Carlo: média, erro padrão e intervalo de confiança."""
from dataclasses import dataclass

import numpy as np
from scipy.stats import norm


@dataclass(frozen=True)
class MCResult:
    price: float       # média amostral (estimativa do preço)
    std_error: float   # erro padrão da média: s / sqrt(n)
    ci_low: float      # limite inferior do IC
    ci_high: float     # limite superior do IC
    n: int             # nº de amostras

    def contains(self, value: float) -> bool:
        return self.ci_low <= value <= self.ci_high


def mc_estimate(samples: np.ndarray, confidence: float = 0.95) -> MCResult:
    """Constrói um MCResult a partir de payoffs JÁ descontados.

    samples: array 1-D com n amostras i.i.d. de e^{-rT} * payoff.
    confidence: nível do IC, por exemplo 0.95 ou 0.99.
    """
    # TODO(human): implementa o estimador.
    #   1. price     = média amostral
    #   2. std_error = desvio padrão amostral (sem viés!) / sqrt(n)
    #   3. z         = quantil da normal para `confidence`. Não fixes 1.96:
    #                  usa norm.ppf(...). Pensa bem no argumento, porque o IC é bilateral.
    #   4. ci_low, ci_high = price -/+ z * std_error
    #   5. return MCResult(...)
    raise NotImplementedError("TODO(human): mc_estimate")
