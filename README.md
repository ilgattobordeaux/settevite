# settevite

A C++ engine to estimate how much capital a life insurer needs to survive a 1-in-200-year bad year.

*Sette vite* is Italian for "seven lives", the number a cat has in Italy.

Open-source C++17 engine that will compute the Solvency Capital Requirement (SCR, Solvency II)
of a toy life insurer by nested Monte Carlo and Multilevel Monte Carlo, with error estimates.
Every result is checked against an exact or reference value.

**Status:** early development. Missions 1 to 4 are complete, up to option pricing checked against Black-Scholes; the SCR engine does not exist yet.

![C++ simulation code above the 100,000 futures it generates](missions/04_call/results/image.png)

## Roadmap
1. [x] Monte Carlo basics: error vs N, confidence intervals, log-log convergence (slope −1/2)
2. [x] Geometric Brownian motion paths; check E[S_T] = S_0 e^{μT}
3. [x] EIOPA yield curve and discount factors
4. [x] Call price by risk-neutral simulation vs Black-Scholes
5. [ ] Stochastic rates: Vasicek, then Hull-White fitted to the EIOPA curve
6. [ ] Toy insurer: savings product with guaranteed rate; assets, liabilities, own funds
7. [ ] Nested simulation and SCR (VaR 99.5%) → v0.1
8. [ ] Acceleration: antithetic variates, Sobol, MLMC → v1.0

## Layout
```
include/, src/       C++ library
missions/NN_name/    one executable per mission + its verification
tests/               C++ tests
scripts/             Python plotting scripts
learning/            Python/NumPy concept exercises (not part of the engine)
```

## Build and run
Needs a C++17 compiler, CMake 3.16+ and Python 3 for the plots.
```bash
python3 -m venv .venv && source .venv/bin/activate
pip install -r requirements.txt cmake
cmake -S . -B build && cmake --build build
./build/mission01 && ./build/mission02 && ./build/mission03 && ./build/mission04
python scripts/plot_mission01.py && python scripts/plot_mission02.py && python scripts/plot_mission03.py && python scripts/plot_mission04.py
ctest --test-dir build
```

## Tools
C++17, CMake, Catch2; Python + matplotlib for plots only.
Free tools only; public EIOPA curves and synthetic data.

## Data source
Interest rates: EIOPA - European Insurance and Occupational Pensions Authority, https://eiopa.europa.eu/.
EIOPA does not endorse this project. Details in `missions/03_curve/README.md`.

## License
Code: MIT, see `LICENSE`. The EIOPA data keeps its own terms, see Data source above.
