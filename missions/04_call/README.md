# Missão 4: preço de uma call por simulação

**Pergunta:** quanto vale hoje o direito de comprar uma ação a 100 € daqui a um ano?
**Resposta:** 10.45 €, pela simulação e pela fórmula exata.

## Como correr

No terminal, na pasta principal do projeto:

```bash
source .venv/bin/activate            # uma vez por terminal
cmake -S . -B build                  # preparar
cmake --build build                  # compilar
./build/mission04                    # simular: tabelas no terminal + CSV
python scripts/plot_mission04.py     # criar o gráfico
open missions/04_call/results/price.png
```

## A receita

Junta as três missões anteriores:

1. Simular muitos preços finais $S_T$ (Missão 2).
2. Em cada um, calcular o ganho da call: $\max(S_T - K, 0)$.
3. Descontar para hoje (Missão 3).
4. Fazer a média, com erro e intervalo de confiança (Missão 1).

$$ \text{preço} = e^{-rT} \cdot \text{média de } \max(S_T - K, 0) $$

Aqui $r$ é uma taxa contínua: $e^{-rT}$ faz o mesmo papel que $1/(1+r)^T$ na Missão 3.

## A ideia nova: a ação cresce à taxa de juro sem risco

Na simulação, a ação cresce a $r$ e não ao crescimento que achamos que vai ter. Parece estranho.
Um exemplo com só dois futuros possíveis, e juros a 0% para simplificar:

| | Hoje | Se subir | Se descer |
|---|---|---|---|
| Ação | 100 | 120 | 90 |
| Call com $K = 100$ | **?** | 20 | 0 |

Alguém pode copiar a call sem a comprar: compra 2/3 de uma ação (66.67 €) e pede 60 € emprestados.

- Se subir: $\tfrac{2}{3} \cdot 120 - 60 = 20$
- Se descer: $\tfrac{2}{3} \cdot 90 - 60 = 0$

Recebe exatamente o mesmo que a call, e gastou $66.67 - 60 = 6.67$ €. Logo a call tem de valer **6.67 €**.
Em nenhum momento foi precisa a probabilidade de a ação subir.

O atalho para chegar ao mesmo número é fingir que a ação cresce, em média, à taxa sem risco. Aqui (0%), isso
obriga a uma probabilidade de subida de 1/3, porque $\tfrac13 \cdot 120 + \tfrac23 \cdot 90 = 100$. A média da call é
$\tfrac13 \cdot 20 = 6.67$ €. Chama-se **preço neutro ao risco**, e é o que a simulação faz.

## A verificação

Para esta opção há uma fórmula exata, a de Black-Scholes. O programa verifica três coisas:

1. Para 5 valores de $K$, a simulação está a menos de 4 erros padrão da fórmula?
2. Repetindo 2000 vezes, cerca de 95% dos intervalos contêm o preço exato?
3. Nos testes, a fórmula dá o valor conhecido 10.4506?

## Resultados (seed 42)

| Futuros simulados | Preço | Margem a 95% |
|---|---|---|
| 100 | 8.61 | ± 2.60 |
| 10 000 | 10.27 | ± 0.28 |
| 1 000 000 | 10.47 | ± 0.03 |
| **Fórmula exata** | **10.45** | |

94.70% dos 2000 intervalos contêm o preço exato (teoria: 95%).

![Preço simulado e preço exato](results/price.png)

## Os ficheiros, pela ordem em que convém lê-los

1. `src/option.cpp`: a receita acima em código, e a fórmula de Black-Scholes. É a peça central.
2. `missions/04_call/main.cpp`: faz as três experiências.
3. `tests/test_option.cpp`: valor de referência, casos extremos e outros parâmetros.
4. `scripts/plot_mission04.py`: desenha o gráfico.

## Para fechar a missão, explica por palavras tuas

1. Porque é que a call não vale mais só porque achamos que a ação vai subir?
2. Se já existe uma fórmula exata, para que serve a simulação?
3. Como sabes que a margem de erro do programa é honesta?

## A imagem de apresentação

```bash
./build/mission04_image
python scripts/plot_mission04_image.py
open missions/04_call/results/image.png
```

Mostra o código real (lido dos ficheiros `.cpp`) e os futuros que ele simulou. Estão desenhados 3 000 dos 100 000.
