# Mission 4: pricing a call by simulation

**Question:** what is the right to buy a stock at €100 one year from now worth today?
**Answer:** €10.45, both by simulation and by the exact formula.

## How to run

From the project root:

```bash
source .venv/bin/activate            # once per terminal
cmake -S . -B build                  # configure
cmake --build build                  # compile
./build/mission04                    # simulate: tables in the terminal + CSV
python scripts/plot_mission04.py     # draw the plot
open missions/04_call/results/price.png
```

## The recipe

It combines the previous three missions:

1. Simulate many final prices $S_T$ (Mission 2).
2. For each one, compute the call's payoff: $\max(S_T - K, 0)$.
3. Discount it to today (Mission 3).
4. Take the mean, with its error and confidence interval (Mission 1).

$$ \text{price} = e^{-rT} \cdot \text{mean of } \max(S_T - K, 0) $$

Here $r$ is a continuously compounded rate: $e^{-rT}$ plays the role of $1/(1+r)^T$ in Mission 3.

## The new idea: the stock grows at the risk-free rate

In the simulation the stock grows at $r$, not at the growth we expect from it. That looks odd.
Here is an example with only two possible futures, and a 0% rate to keep it simple:

| | Today | If it rises | If it falls |
|---|---|---|---|
| Stock | 100 | 120 | 90 |
| Call with $K = 100$ | **?** | 20 | 0 |

The call can be copied without buying it: buy 2/3 of a share (€66.67) and borrow €60.

- If it rises: $\tfrac{2}{3} \cdot 120 - 60 = 20$
- If it falls: $\tfrac{2}{3} \cdot 90 - 60 = 0$

This pays exactly what the call pays, and it cost $66.67 - 60 = 6.67$ €. So the call must be worth **€6.67**.
The probability of the stock rising was never needed.

The shortcut to the same number is to pretend that the stock grows, on average, at the risk-free rate. Here (0%) that
requires a probability of 1/3 of rising, because $\tfrac13 \cdot 120 + \tfrac23 \cdot 90 = 100$. The call's mean payoff is then
$\tfrac13 \cdot 20 = 6.67$ €. This is **risk-neutral pricing**, and it is what the simulation does.

## Verification

This option has an exact formula, Black-Scholes. Three checks:

1. For 5 values of $K$, is the simulation within 4 standard errors of the formula?
2. Over 2000 repetitions, do about 95% of the intervals contain the exact price?
3. In the tests, does the formula give the known value 10.4506?

## Results (seed 42)

| Simulated futures | Price | 95% margin |
|---|---|---|
| 100 | 8.61 | ± 2.60 |
| 10,000 | 10.27 | ± 0.28 |
| 1,000,000 | 10.47 | ± 0.03 |
| **Exact formula** | **10.45** | |

94.70% of the 2000 intervals contain the exact price (theory: 95%).

![Simulated and exact price](results/price.png)

## Files, in reading order

1. `src/option.cpp`: the recipe above in code, and the Black-Scholes formula. This is the core.
2. `missions/04_call/main.cpp`: runs the three experiments.
3. `tests/test_option.cpp`: reference value, extreme cases and other parameters.
4. `scripts/plot_mission04.py`: draws the plot.

## Check your understanding

1. Why is the call not worth more just because we think the stock will rise?
2. If there is an exact formula, what is the simulation for?
3. How do you know that the program's margin of error is honest?

## Presentation image

```bash
./build/mission04_image
python scripts/plot_mission04_image.py
open missions/04_call/results/image.png
```

It shows the real code (read from the `.cpp` files) and the futures it simulated. 3,000 of the 100,000 are drawn.
