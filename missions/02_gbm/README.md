# Missão 2: simular o preço de uma ação

**Pergunta:** como se inventam futuros realistas para uma ação?
**Resposta:** dia a dia, com uma pequena tendência e um choque aleatório.

## Como correr

No terminal, na pasta principal do projeto:

```bash
source .venv/bin/activate            # uma vez por terminal
cmake -S . -B build                  # preparar
cmake --build build                  # compilar
./build/mission02                    # simular: tabela no terminal + CSV
python scripts/plot_mission02.py     # criar o gráfico
open missions/02_gbm/results/paths.png
```

## A ideia

Em cada dia, o preço é multiplicado por um fator aleatório:

$$ S_{\text{amanhã}} = S_{\text{hoje}} \cdot e^{(\mu - \sigma^2/2)\,\Delta t \;+\; \sigma\sqrt{\Delta t}\,Z} $$

| Símbolo | O que é | Valor usado |
|---|---|---|
| $\mu$ | crescimento médio por ano | 5% |
| $\sigma$ | volatilidade: quanto o preço abana por ano | 20% |
| $\Delta t$ | um dia de bolsa, em anos | 1/252 |
| $Z$ | o acaso: número de uma normal, média 0 e desvio 1 | sorteado |

Chama-se **movimento browniano geométrico** (GBM). "Geométrico" porque se multiplica em vez de somar:
assim o preço nunca fica negativo.

## Um dia, com números

Preço hoje: 100. O abanão típico de um dia é $0.20 / \sqrt{252} \approx 1.26\%$.

- Dia bom ($Z = 1$): $100 \cdot e^{0.00012 + 0.0126} \approx 101.28$
- Dia mau ($Z = -1$): $100 \cdot e^{0.00012 - 0.0126} \approx 98.76$

A tendência diária (0.012%) quase não se vê: num dia manda o acaso, e a tendência só aparece ao fim de muito tempo.

É $\sqrt{\Delta t}$ pela razão da Missão 1: subidas e descidas cancelam-se em parte, por isso
o abanão cresce com a raiz do tempo.

## Porque é que aparece $-\sigma^2/2$

Imagina um ano com $\sigma = 0.2$, sem tendência, e só dois futuros possíveis:

- sobe: $100 \cdot e^{+0.2} = 122.14$
- desce: $100 \cdot e^{-0.2} = 81.87$

A média é **102.01**, e não 100: ao multiplicar, as subidas ganham mais do que as descidas perdem.
Esse extra é cerca de $e^{\sigma^2/2} = e^{0.02} \approx 1.02$. O termo $-\sigma^2/2$ retira-o,
para que a média cresça exatamente a $\mu$.

## A verificação

A média exata é conhecida:

$$ E[S_T] = S_0 \, e^{\mu T} = 100 \cdot e^{0.05} \approx 105.13 $$

O programa simula 100 000 trajetórias de um ano e verifica duas coisas:

1. **A média:** está a menos de 4 erros padrão do valor exato, em vários momentos do ano?
2. **O leque:** cerca de 90% dos preços finais caem dentro da faixa onde a teoria põe 90%?

A primeira testa a tendência; a segunda testa a volatilidade.

## Resultados (seed 42, 100 000 trajetórias)

| | simulado | exato |
|---|---|---|
| Preço médio ao fim de um ano | 105.14 (erro padrão 0.07) | 105.13 |
| Preços finais dentro da faixa de 90% | 90.09% | 90% |

![300 futuros simulados](results/paths.png)

## Os ficheiros, pela ordem em que convém lê-los

1. `src/gbm.cpp`: cria uma trajetória. É a peça central.
2. `src/random.cpp`: sorteia os números. Basta saber o que devolve, não é preciso decorar a fórmula.
3. `missions/02_gbm/main.cpp`: simula 100 000 trajetórias e verifica a média e o leque.
4. `scripts/plot_mission02.py`: desenha o leque.
5. `tests/test_gbm.cpp`: testa casos com resposta conhecida, como volatilidade zero.

## Para fechar a missão, explica por palavras tuas

1. Num só dia, o que pesa mais no preço: a tendência ou o acaso?
2. Porque é que existe o termo $-\sigma^2/2$?
3. Porque é que verificar só a média não chega, e é preciso verificar também o leque?
