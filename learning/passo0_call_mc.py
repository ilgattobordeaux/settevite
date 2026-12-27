import numpy as np

# Parâmetros da opção
S0 = 100      # preço atual da ação
K = 100       # strike
r = 0.05      # taxa sem risco
sigma = 0.2   # volatilidade
T = 1.0       # maturidade (anos)
n = 1_000_000 # nº de simulações

rng = np.random.default_rng(42)

# 1. Números aleatórios normais
Z = rng.standard_normal(n)

# 2. Preço da ação no fim do ano (GBM) e payoff da call
ST = S0 * np.exp((r - 0.5 * sigma**2) * T + sigma * np.sqrt(T) * Z)
payoff = np.maximum(ST - K, 0)

# 3. Média descontada + erro padrão
desconto = np.exp(-r * T)
preco = desconto * payoff.mean()
erro = desconto * payoff.std(ddof=1) / np.sqrt(n)

print(f"Preço MC: {preco:.4f} ± {1.96 * erro:.4f}")
