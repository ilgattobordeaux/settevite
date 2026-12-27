#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <cmath>
#include <random>
#include <stdexcept>

#include "mc/estimator.hpp"
#include "mc/pi.hpp"

using Catch::Matchers::WithinAbs;

TEST_CASE("Média, erro padrão e IC iguais às contas à mão") {
    // {1,2,3,4,5}: média 3, variância 10/4 = 2.5, erro padrão sqrt(2.5/5) = sqrt(0.5)
    mc::RunningStats stats;
    for (double x : {1.0, 2.0, 3.0, 4.0, 5.0}) stats.add(x);
    const mc::Estimate est = stats.estimate();

    REQUIRE(est.n == 5);
    REQUIRE_THAT(est.mean, WithinAbs(3.0, 1e-12));
    REQUIRE_THAT(est.std_error, WithinAbs(std::sqrt(0.5), 1e-12));
    REQUIRE_THAT(est.ci_high - est.mean, WithinAbs(1.959963984540054 * std::sqrt(0.5), 1e-12));
    REQUIRE_THAT(est.mean - est.ci_low, WithinAbs(1.959963984540054 * std::sqrt(0.5), 1e-12));
}

TEST_CASE("A variância resiste a números muito grandes") {
    // Mesmos desvios, deslocados 1e9: somar x^2 diretamente perderia aqui a precisão.
    mc::RunningStats stats;
    for (double x : {1.0, 2.0, 3.0, 4.0, 5.0}) stats.add(1e9 + x);
    REQUIRE_THAT(stats.estimate().std_error, WithinAbs(std::sqrt(0.5), 1e-6));
}

TEST_CASE("Menos de 2 amostras dá erro") {
    mc::RunningStats stats;
    REQUIRE_THROWS_AS(stats.estimate(), std::logic_error);
    stats.add(1.0);
    REQUIRE_THROWS_AS(stats.estimate(), std::logic_error);
}

TEST_CASE("pi: a estimativa e o erro padrão batem com os valores exatos") {
    const double pi = std::acos(-1.0);
    std::mt19937_64 rng(42);
    const mc::Estimate est = mc::estimate_pi(1'000'000, rng);
    const double exact_se = std::sqrt(pi * (4.0 - pi) / 1e6);

    REQUIRE_THAT(est.mean, WithinAbs(pi, 4.0 * exact_se));
    REQUIRE_THAT(est.std_error, WithinAbs(exact_se, 0.01 * exact_se));
}

TEST_CASE("Mesma seed, mesmo resultado") {
    std::mt19937_64 a(7), b(7);
    REQUIRE(mc::estimate_pi(10'000, a).mean == mc::estimate_pi(10'000, b).mean);
}
