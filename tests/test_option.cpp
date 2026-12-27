#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <cmath>
#include <random>
#include <stdexcept>

#include "mc/option.hpp"

using Catch::Matchers::WithinAbs;

TEST_CASE("Black-Scholes dá o valor de referência") {
    REQUIRE_THAT(mc::black_scholes_call({100, 100, 0.05, 0.20, 1.0}), WithinAbs(10.450583572, 1e-8));
}

TEST_CASE("Black-Scholes em casos extremos") {
    // Strike quase 0: a call vale a ação menos o strike descontado.
    REQUIRE_THAT(mc::black_scholes_call({100, 1, 0.05, 0.20, 1.0}), WithinAbs(100 - std::exp(-0.05), 1e-9));
    // Strike muito acima do preço: não vale praticamente nada.
    REQUIRE_THAT(mc::black_scholes_call({100, 1000, 0.05, 0.20, 1.0}), WithinAbs(0.0, 1e-9));
}

TEST_CASE("A simulação bate com Black-Scholes, com outros parâmetros") {
    const mc::CallOption option{50.0, 55.0, 0.02, 0.35, 2.5};
    std::mt19937_64 rng(11);
    const mc::Estimate est = mc::price_call(option, 500'000, rng);
    REQUIRE_THAT(est.mean, WithinAbs(mc::black_scholes_call(option), 4.0 * est.std_error));
}

TEST_CASE("Opções inválidas dão erro") {
    std::mt19937_64 rng(1);
    REQUIRE_THROWS_AS(mc::black_scholes_call({100, 100, 0.05, 0.0, 1.0}), std::invalid_argument);
    REQUIRE_THROWS_AS(mc::price_call({100, -1, 0.05, 0.2, 1.0}, 10, rng), std::invalid_argument);
}
