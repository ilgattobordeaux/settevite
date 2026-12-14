# monte-carlo-pricing-engine
Monte Carlo option pricing engine in Python (GBM, Heston), with variance
reduction and Greeks, validated against Black-Scholes.

## Roadmap
- [x] Monte Carlo basics (π estimation with confidence intervals)
- [ ] GBM + European options, validated vs Black-Scholes
- [ ] Convergence analysis
- [ ] Variance reduction
- [ ] Path-dependent options and Greeks
- [ ] Heston model

## Layout
```
src/mcpricer/   models.py · payoffs.py · estimator.py · analytic.py (Black-Scholes)
tests/          pytest suite (MC vs Black-Scholes)
examples/       runnable scripts
```

## Running
```
python -m venv .venv && source .venv/bin/activate
pip install -e ".[dev]"
pytest
python examples/call_mc.py
```
