# Mission 1: Monte Carlo basics with π

**Question:** if I simulate more, how much does the error fall?
**Answer:** 100 times more simulations give 10 times less error.

## How to run

From the project root:

```bash
source .venv/bin/activate            # once per terminal
cmake -S . -B build                  # configure
cmake --build build                  # compile
./build/mission01                    # simulate: table in the terminal + CSV
python scripts/plot_mission01.py     # draw the plot
open missions/01_pi/results/convergence.png
```

Tests: `ctest --test-dir build`

## The idea

A quarter circle of radius 1 inside a square of side 1 covers $\pi/4$ of its area.
Throw $N$ random points. Each one counts 4 if it lands inside and 0 if it lands outside. Their mean estimates $\pi$.

## The error

A point lands inside with probability $p = \pi/4 \approx 0.785$. The spread of a single point is

$$ \sigma = 4\sqrt{p(1-p)} \approx 1.642 $$

and the spread of the mean of $N$ points, the **standard error**, is

$$ SE = \frac{\sigma}{\sqrt{N}} $$

In practice $\sigma$ is unknown, so the code estimates it from the same data ($s$).

**Example:** with $N = 10\,000$, $SE = 1.642 / 100 = 0.0164$.

## The confidence interval

$$ \text{mean} \pm 1.96 \cdot SE $$

In the example the margin is $\pm 0.032$. "95%" means that, repeating everything many times,
about 95% of the intervals contain the true $\pi$. The program counts exactly that.

## Why a log-log plot

$$ \log(\text{error}) = \log \sigma - \tfrac{1}{2} \log N $$

This is a line with slope $-1/2$. If the measured points follow it, the theory holds.

## Results (seed 42, 400 runs for each N)

| | measured | theory |
|---|---|---|
| Slope | −0.5013 | −0.5 |
| Intervals that contain π | 94.28% | 95% |

![Error against N](results/convergence.png)

## Files, in reading order

1. `src/pi.cpp`: throws the points.
2. `src/estimator.cpp`: mean, standard error and interval. Reused by the other missions.
3. `missions/01_pi/main.cpp`: repeats for several N, measures the error and checks the slope.
4. `scripts/plot_mission01.py`: draws the plot.
5. `tests/test_estimator.cpp`: compares with hand calculations.

## Check your understanding

1. Why do 100 times more points give only 10 times less error?
2. What does "95% confidence interval" mean?
3. Why run 400 times for each N instead of once?
