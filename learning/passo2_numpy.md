# Passo 2: NumPy (fazer as contas a 1 milhão de números sem `for`)

**Objetivo:** no fim, consegues ler a primeira metade do `passo0_call_mc.py`.
**Como usar:** corre `python learning/passo2_numpy.py` e lê esta página ao lado do output.

---

## 1. Lista vs array

No passo 1, `precos - K` dava erro porque `precos` era uma **lista**. A lista do Python é flexível
(pode misturar números, texto, o que for), mas não sabe fazer contas.

Um **array NumPy** é o que conheces de C++: um bloco contínuo de memória só com números do mesmo tipo,
como um `double v[1000000]`. Com um array, as contas aplicam-se **a todos os elementos de uma vez**:

```python
precos = np.array([130, 115, 105, 90])
precos - K                 # [ 30  15   5 -10]
np.maximum(precos - K, 0)  # [30 15  5  0]   ← o payoff, para todos de uma vez
```

**Atenção:** `max` (do Python) compara **dois números**. `np.maximum` compara **elemento a elemento**.
Com arrays usa sempre `np.maximum`.

O `import numpy as np` no topo do ficheiro é como um `#include`, e o `as np` dá-lhe uma alcunha curta.

## 2. Comparações dão arrays de True/False

```python
precos > 110                       # [ True  True False False]
np.count_nonzero(precos > 110)     # 2   (conta os True)
```

É assim que o `passo0_pi.py` conta os pontos dentro do círculo: `np.count_nonzero(... <= 1)`.

## 3. Números aleatórios

```python
rng = np.random.default_rng(42)    # ≈ std::mt19937 gen(42);
finais = rng.normal(100, 20, n)    # n números de uma normal com média 100 e desvio 20
```

- A **seed** (42) faz com que os números sejam sempre os mesmos de cada vez que corres o programa.
  Isso é essencial para testar.
- Este modelo de preços é **de brincar**: serve só para treinar o NumPy. O modelo a sério
  (movimento browniano geométrico) é a Missão 2.

## 4. Porque é que se evita o `for`

No teu computador: **ciclo `for` ≈ 84 ms, NumPy ≈ 1 ms, ou seja ~74× mais rápido.**

O motivo: o Python interpreta cada volta do `for` (lê, verifica tipos, cria um objeto novo para
cada número...). O NumPy faz **um único** ciclo em C compilado sobre o bloco de `double`s. É o
mesmo ciclo que escreverias em C++, só que já está escrito por ti.

Regra prática: **se estás a fazer um `for` sobre os elementos de um array, quase sempre há
uma operação NumPy que faz o mesmo.**

## 5. Resumir um array

```python
ganhos.mean()        # média
ganhos.std(ddof=1)   # desvio padrão (com n-1 no denominador, mais detalhes na Missão 1)
ganhos.size          # nº de elementos
```

---

## Exercício: `passo2_exercicio.py`

Preenche os 4 `TODO(human)`, **sem nenhum `for`**. Valores certos, para confirmares:

| | valor esperado |
|---|---|
| Lucro médio | −2.4694 |
| Fração de cenários com lucro | 0.3009 |

## Perguntas para pensares (estilo entrevista)

1. Porque é que `max(finais - K, 0)` dá erro mas `np.maximum(finais - K, 0)` não?
2. O lucro médio deu **negativo**. Quer dizer que neste modelo de brincar o bilhete a 10.45 € está caro
   ou barato? Qual seria o preço "justo" neste modelo? (Pista: olha para o ponto 5 do output.)
3. Se mudares a seed de 42 para 7, os resultados mudam? Muito ou pouco? Porquê?
   (Liga isto à tabela das 3 tentativas do passo 0.)
