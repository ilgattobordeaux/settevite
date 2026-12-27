"""Passo 2, exercício. Regra: nenhum `for`! Só operações de NumPy."""
import numpy as np

K = 100
premio = 10.45

rng = np.random.default_rng(42)
finais = rng.normal(100, 20, 1_000_000)   # 1 milhão de preços finais

# TODO(human) a): array com o ganho de cada cenário (como no passo1, mas para todos de uma vez)
ganhos = ...

# TODO(human) b): array com o lucro de cada cenário (ganho - prémio)
lucros = ...

# TODO(human) c): lucro médio (um número)
lucro_medio = ...

# TODO(human) d): fração dos cenários em que tens lucro > 0 (um número entre 0 e 1)
#                pista: comparação + np.count_nonzero, a dividir pelo total
fracao_lucro = ...

print(f"Lucro médio: {lucro_medio:.4f}")
print(f"Fração de cenários com lucro: {fracao_lucro:.4f}")
