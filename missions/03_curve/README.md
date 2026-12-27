# Missão 3: curva de juros e fatores de desconto

**Pergunta:** quanto vale hoje dinheiro que só se recebe (ou paga) no futuro?
**Resposta:** menos do que o valor escrito, e tanto menos quanto mais longe estiver e mais alta for a taxa.

## Como correr

No terminal, na pasta principal do projeto:

```bash
source .venv/bin/activate            # uma vez por terminal
cmake -S . -B build                  # preparar
cmake --build build                  # compilar
./build/mission03                    # calcular: tabela no terminal + CSV
python scripts/plot_mission03.py     # criar o gráfico
open missions/03_curve/results/curve.png
```

## A ideia

Com uma taxa anual $r_t$ para o prazo de $t$ anos, 1 € recebido daqui a $t$ anos vale hoje

$$ P(t) = \frac{1}{(1 + r_t)^t} $$

Chama-se **fator de desconto**. A taxa depende do prazo, e a lista de taxas é a **curva de juros**.

**Exemplo com a curva real:** a taxa a 30 anos é 3.238%. Então $100 / 1.03238^{30} = 38.44$ €.

## Os dados

Curva do euro da EIOPA de 30 de novembro de 2026, sem ajustamento de volatilidade, para prazos de 1 a 150 anos.
Até aos 20 anos vem do mercado. Daí para a frente é extrapolada para uma taxa de longo prazo de 3.30%.

Fonte: EIOPA - European Insurance and Occupational Pensions Authority, <https://eiopa.europa.eu/>.
This document has been drafted using material downloaded from EIOPA website. EIOPA does not endorse this
publication and in no way is liable for copyright or other intellectual property rights infringements nor for
any damages caused to third-parties through this publication.

## A verificação

A EIOPA publica também os coeficientes com que constrói a curva (método de Smith-Wilson).
Com eles calculámos os 150 fatores por um segundo caminho. Os dois têm de coincidir, a menos do
arredondamento das taxas publicadas (5 casas decimais). Não é preciso saber a fórmula: o que importa é
serem dois caminhos diferentes para o mesmo número.

## Resultados

| Pagamento | Vale hoje | Se as taxas descerem 1 ponto percentual |
|---|---|---|
| 100 € daqui a 10 anos | 73.02 € | 80.49 € |
| 100 € daqui a 30 anos | 38.44 € | 51.48 € |
| 100 € por ano durante 30 anos | 1902.13 € | 2168.89 € (+14.0%) |

A descida igual em todos os prazos é uma simplificação nossa, não o choque oficial da Solvência II.

Maior diferença para a referência nos 150 prazos: 0.00005 por cada euro.

![Curva de juros e valor de hoje](results/curve.png)

## Os ficheiros, pela ordem em que convém lê-los

1. `src/yield_curve.cpp`: calcula os fatores de desconto. É a peça central.
2. `missions/03_curve/main.cpp`: lê a curva, desconta os pagamentos e faz a verificação.
3. `tests/test_yield_curve.cpp`: contas feitas à mão e casos inválidos.
4. `scripts/plot_mission03.py`: desenha os gráficos.
5. `scripts/extract_eiopa_curve.py`: só para atualizar a curva. Podes saltar.

## Para fechar a missão, explica por palavras tuas

1. Porque é que uma descida das taxas aumenta o valor de hoje de uma promessa?
2. Porque é que essa descida afeta mais uma promessa a 30 anos do que uma a 1 ano?
3. Porque é que é uma boa verificação chegar aos mesmos fatores por dois caminhos diferentes?
