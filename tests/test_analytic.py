import pytest

from mcpricer.analytic import bs_call, bs_put

ATM = dict(S0=100, K=100, r=0.05, sigma=0.2, T=1.0)


def test_bs_call_known_value():
    # Valor de referência (Hull): 10.4506
    assert bs_call(**ATM) == pytest.approx(10.450584, abs=1e-6)


def test_put_call_parity():
    import math
    lhs = bs_call(**ATM) - bs_put(**ATM)
    rhs = ATM["S0"] - ATM["K"] * math.exp(-ATM["r"] * ATM["T"])
    assert lhs == pytest.approx(rhs, abs=1e-10)
