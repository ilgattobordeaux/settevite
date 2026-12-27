# Mission 3: yield curve and discount factors

**Question:** what is money received (or paid) in the future worth today?
**Answer:** less than its face value, and the further away or the higher the rate, the less it is worth.

## How to run

From the project root:

```bash
source .venv/bin/activate            # once per terminal
cmake -S . -B build                  # configure
cmake --build build                  # compile
./build/mission03                    # compute: table in the terminal + CSV
python scripts/plot_mission03.py     # draw the plot
open missions/03_curve/results/curve.png
```

## The idea

With an annual rate $r_t$ for a maturity of $t$ years, €1 received in $t$ years is worth today

$$ P(t) = \frac{1}{(1 + r_t)^t} $$

This is the **discount factor**. The rate depends on the maturity, and the list of rates is the **yield curve**.

**Example with the real curve:** the 30-year rate is 3.238%, so $100 / 1.03238^{30} = 38.44$ €.

## Data

EIOPA euro curve of 30 November 2026, without volatility adjustment, for maturities of 1 to 150 years.
Up to 20 years it comes from the market. Beyond that it is extrapolated towards a long-term rate of 3.30%.

Source: EIOPA - European Insurance and Occupational Pensions Authority, <https://eiopa.europa.eu/>.
This document has been drafted using material downloaded from EIOPA website. EIOPA does not endorse this
publication and in no way is liable for copyright or other intellectual property rights infringements nor for
any damages caused to third-parties through this publication.

## Verification

EIOPA also publishes the coefficients it uses to build the curve (Smith-Wilson method).
From them, the 150 factors are computed a second way. Both must agree, up to the
rounding of the published rates (5 decimals).

## Results

| Payment | Worth today | If rates fall by 1 percentage point |
|---|---|---|
| €100 in 10 years | €73.02 | €80.49 |
| €100 in 30 years | €38.44 | €51.48 |
| €100 a year for 30 years | €1902.13 | €2168.89 (+14.0%) |

The equal fall at every maturity is a simplification, not the official Solvency II shock.

Largest difference from the reference over the 150 maturities: 0.00005 per euro.

![Yield curve and value today](results/curve.png)

## Files, in reading order

1. `src/yield_curve.cpp`: computes the discount factors. This is the core.
2. `missions/03_curve/main.cpp`: reads the curve, discounts the payments and runs the check.
3. `tests/test_yield_curve.cpp`: hand calculations and invalid cases.
4. `scripts/plot_mission03.py`: draws the plots.
5. `scripts/extract_eiopa_curve.py`: only needed to update the curve.

## Check your understanding

1. Why does a fall in rates raise today's value of a promise?
2. Why does it affect a 30-year promise more than a 1-year one?
3. Why is reaching the same factors by two different routes a good check?
