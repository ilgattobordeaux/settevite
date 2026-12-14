import numpy as np
import pytest

from mcpricer.analytic import bs_call
from mcpricer.estimator import mc_estimate
from mcpricer.models import gbm_terminal
from mcpricer.payoffs import call_payoff

S0, K, r, sigma, T = 100, 100, 0.05, 0.2, 1.0
BS = bs_call(S0, K, r, sigma, T)


def discounted_call(n, rng):
    return np.exp(-r * T) * call_payoff(gbm_terminal(S0, r, sigma, T, n, rng), K)


def test_hand_computed_example():
    # [1,2,3,4,5]: média 3, s = sqrt(2.5), SE = sqrt(2.5)/sqrt(5) = sqrt(0.5)
    res = mc_estimate(np.array([1.0, 2.0, 3.0, 4.0, 5.0]))
    assert res.price == pytest.approx(3.0)
    assert res.std_error == pytest.approx(np.sqrt(0.5))
    assert res.ci_high - res.price == pytest.approx(1.959964 * np.sqrt(0.5), rel=1e-6)
    assert res.n == 5


def test_higher_confidence_gives_wider_interval():
    x = discounted_call(10_000, np.random.default_rng(0))
    r95, r99 = mc_estimate(x, 0.95), mc_estimate(x, 0.99)
    assert (r99.ci_high - r99.ci_low) > (r95.ci_high - r95.ci_low)


def test_call_price_ci_contains_black_scholes():
    res = mc_estimate(discounted_call(1_000_000, np.random.default_rng(42)))
    assert res.contains(BS)


def test_std_error_scales_as_one_over_sqrt_n():
    rng = np.random.default_rng(1)
    se_small = mc_estimate(discounted_call(100_000, rng)).std_error
    se_big = mc_estimate(discounted_call(400_000, rng)).std_error
    assert se_small / se_big == pytest.approx(2.0, rel=0.05)


def test_ci_coverage_is_close_to_nominal():
    # Em 400 repetições independentes, ~95% dos IC devem conter o preço BS.
    rng = np.random.default_rng(123)
    hits = sum(mc_estimate(discounted_call(5_000, rng)).contains(BS) for _ in range(400))
    assert 0.92 <= hits / 400 <= 0.98
