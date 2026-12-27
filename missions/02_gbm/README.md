# Mission 2: simulating a stock price

**Question:** how do you make up realistic futures for a stock?
**Answer:** day by day, with a small trend and a random shock.

## How to run

From the project root:

```bash
source .venv/bin/activate            # once per terminal
cmake -S . -B build                  # configure
cmake --build build                  # compile
./build/mission02                    # simulate: table in the terminal + CSV
python scripts/plot_mission02.py     # draw the plot
open missions/02_gbm/results/paths.png
```

## The idea

Each day the price is multiplied by a random factor:

$$ S_{\text{tomorrow}} = S_{\text{today}} \cdot e^{(\mu - \sigma^2/2)\,\Delta t \;+\; \sigma\sqrt{\Delta t}\,Z} $$

| Symbol | Meaning | Value used |
|---|---|---|
| $\mu$ | average growth per year | 5% |
| $\sigma$ | volatility: how much the price moves in a year | 20% |
| $\Delta t$ | one trading day, in years | 1/252 |
| $Z$ | chance: a normal number with mean 0 and standard deviation 1 | drawn |

This is **geometric Brownian motion** (GBM). "Geometric" because it multiplies instead of adding,
so the price never goes negative.

## One day, with numbers

Price today: 100. The typical move in one day is $0.20 / \sqrt{252} \approx 1.26\%$.

- Good day ($Z = 1$): $100 \cdot e^{0.00012 + 0.0126} \approx 101.28$
- Bad day ($Z = -1$): $100 \cdot e^{0.00012 - 0.0126} \approx 98.76$

The daily trend (0.012%) is barely visible: chance dominates a single day, and the trend only shows over a long time.

The $\sqrt{\Delta t}$ has the same origin as in Mission 1: ups and downs partly cancel, so
the typical move grows with the square root of time.

## Why there is a $-\sigma^2/2$

Take one year with $\sigma = 0.2$, no trend, and only two possible futures:

- up: $100 \cdot e^{+0.2} = 122.14$
- down: $100 \cdot e^{-0.2} = 81.87$

The mean is **102.01**, not 100: when multiplying, ups gain more than downs lose.
The excess is about $e^{\sigma^2/2} = e^{0.02} \approx 1.02$. The $-\sigma^2/2$ term removes it,
so that the mean grows at exactly $\mu$.

## Verification

The exact mean is known:

$$ E[S_T] = S_0 \, e^{\mu T} = 100 \cdot e^{0.05} \approx 105.13 $$

The program simulates 100,000 one-year paths and checks two things:

1. **The mean:** is it within 4 standard errors of the exact value at several points in the year?
2. **The spread:** do about 90% of the final prices fall inside the band where theory puts 90%?

The first tests the trend; the second tests the volatility.

## Results (seed 42, 100,000 paths)

| | simulated | exact |
|---|---|---|
| Mean price after one year | 105.14 (standard error 0.07) | 105.13 |
| Final prices inside the 90% band | 90.09% | 90% |

![300 simulated futures](results/paths.png)

## Files, in reading order

1. `src/gbm.cpp`: builds one path. This is the core.
2. `src/random.cpp`: draws the random numbers.
3. `missions/02_gbm/main.cpp`: simulates 100,000 paths and checks the mean and the spread.
4. `scripts/plot_mission02.py`: draws the fan of paths.
5. `tests/test_gbm.cpp`: cases with a known answer, such as zero volatility.

## Check your understanding

1. In a single day, what matters more for the price: the trend or chance?
2. Why is there a $-\sigma^2/2$ term?
3. Why is checking the mean not enough, and the spread has to be checked too?
