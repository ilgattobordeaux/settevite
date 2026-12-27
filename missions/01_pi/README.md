# Missão 1: Monte Carlo básico com π

**Pergunta:** se simular mais, quanto é que o erro diminui?
**Resposta:** 100 vezes mais simulações dão 10 vezes menos erro.

## Como correr

No terminal, na pasta principal do projeto:

```bash
source .venv/bin/activate            # 1. uma vez por terminal
cmake -S . -B build                  # 2. preparar (só da primeira vez)
cmake --build build                  # 3. compilar
./build/mission01                    # 4. simular: tabela no terminal + CSV
python scripts/plot_mission01.py     # 5. criar o gráfico
open missions/01_pi/results/convergence.png   # 6. ver a imagem
```

Testes: `ctest --test-dir build`

Se `cmake` não existir: `pip install cmake`, com o `.venv` ativo.

## A ideia

Um quarto de círculo de raio 1 dentro de um quadrado de lado 1 ocupa $\pi/4$ da área.
Atiramos $N$ pontos ao acaso. Cada ponto vale 4 se cair dentro e 0 se cair fora. A média é a estimativa de $\pi$.

## O erro

Um ponto cai dentro com probabilidade $p = \pi/4 \approx 0.785$. O espalhamento de um só ponto é

$$ \sigma = 4\sqrt{p(1-p)} \approx 1.642 $$

e o da média de $N$ pontos, o **erro padrão**, é

$$ SE = \frac{\sigma}{\sqrt{N}} $$

Na prática não se conhece $\sigma$, por isso o código estima-o com os próprios dados ($s$).

**Exemplo:** com $N = 10\,000$, $SE = 1.642 / 100 = 0.0164$.

## O intervalo de confiança

$$ \text{média} \pm 1.96 \cdot SE $$

No exemplo, a margem é $\pm 0.032$. "95%" quer dizer que, repetindo tudo muitas vezes,
cerca de 95% dos intervalos contêm o verdadeiro $\pi$. O programa conta isso mesmo.

## Porquê um gráfico log-log

$$ \log(\text{erro}) = \log \sigma - \tfrac{1}{2} \log N $$

É uma reta com declive $-1/2$. Se os pontos medidos seguirem a reta, a teoria confirma-se.

## Resultados (seed 42, 400 repetições por cada N)

| | medido | teoria |
|---|---|---|
| Declive | −0.5013 | −0.5 |
| Intervalos que contêm π | 94.28% | 95% |

![Erro em função de N](results/convergence.png)

## Os ficheiros, pela ordem em que convém lê-los

1. `src/pi.cpp`: atira os pontos.
2. `src/estimator.cpp`: calcula a média, o erro padrão e o intervalo. É a peça que reutilizamos nas outras missões.
3. `missions/01_pi/main.cpp`: repete para vários N, mede o erro e verifica o declive.
4. `scripts/plot_mission01.py`: desenha o gráfico.
5. `tests/test_estimator.cpp`: compara com contas feitas à mão.

## Para fechar a missão, explica por palavras tuas

1. Porque é que 100 vezes mais pontos só dão 10 vezes menos erro?
2. O que quer dizer "intervalo de confiança a 95%"?
3. Porque é que repetimos 400 vezes para cada N, em vez de uma?
