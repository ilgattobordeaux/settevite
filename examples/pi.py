import numpy as np

n = 10_000_000       # nº total de pontos
bloco = 1_000_000    # pontos por bloco (limita a memória usada)

rng = np.random.default_rng(42)

# 1. Contar pontos dentro do quarto de círculo, bloco a bloco
dentro = 0
for _ in range(n // bloco): # n//bloco dá um num inteiro
    pts = rng.random((bloco, 2))              # coluna 0 = x, coluna 1 = y
    dentro += np.count_nonzero((pts**2).sum(axis=1) <= 1)

# 2. Estimativa + erro padrão (p = fração dentro ~ Bernoulli(pi/4))
p = dentro / n # n/etc dá um num nao necessariamente inteiro
pi_est = 4 * p
erro = 4 * np.sqrt(p * (1 - p) / n)

print(f"π MC: {pi_est:.5f} ± {1.96 * erro:.5f}  (IC 95%)")
print(f"π real: {np.pi:.5f}")
