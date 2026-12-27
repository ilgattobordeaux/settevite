#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <cmath>
#include <random>
#include <stdexcept>

#include "mc/estimator.hpp"
#include "mc/gbm.hpp"
#include "mc/random.hpp"

using Catch::Matchers::WithinAbs;
using Catch::Matchers::WithinRel;

TEST_CASE("standard_normal tem média 0 e variância 1") {
    std::mt19937_64 rng(1);
    mc::RunningStats z, z_squared;
    for (int i = 0; i < 1'000'000; ++i) {
        const double x = mc::standard_normal(rng);
        z.add(x);
        z_squared.add(x * x);
    }
    REQUIRE_THAT(z.estimate().mean, WithinAbs(0.0, 4.0 * z.estimate().std_error));
    REQUIRE_THAT(z_squared.estimate().mean, WithinAbs(1.0, 4.0 * z_squared.estimate().std_error));
}

TEST_CASE("GBM sem volatilidade cresce exatamente como juros compostos") {
    std::mt19937_64 rng(1);
    const mc::GbmParams params{100.0, 0.05, 0.0};
    const auto path = mc::simulate_gbm_path(params, 2.0, 24, rng);
    REQUIRE(path.size() == 25);
    REQUIRE(path.front() == 100.0);
    REQUIRE_THAT(path[12], WithinRel(100.0 * std::exp(0.05), 1e-12));
    REQUIRE_THAT(path.back(), WithinRel(100.0 * std::exp(0.10), 1e-12));
}

TEST_CASE("GBM: média e volatilidade certas, qualquer que seja o número de passos") {
    const mc::GbmParams params{100.0, 0.08, 0.30};
    const double years = 2.0;
    for (int steps : {1, 10}) {
        std::mt19937_64 rng(3);
        mc::RunningStats price, log_dev_sq;
        for (int i = 0; i < 200'000; ++i) {
            const double s = mc::simulate_gbm_path(params, years, steps, rng).back();
            const double dev = std::log(s / 100.0) - (0.08 - 0.045) * years;
            price.add(s);
            log_dev_sq.add(dev * dev);
        }
        const auto m = price.estimate();
        const auto v = log_dev_sq.estimate();
        REQUIRE_THAT(m.mean, WithinAbs(100.0 * std::exp(0.16), 4.0 * m.std_error));
        REQUIRE_THAT(v.mean, WithinAbs(0.09 * years, 4.0 * v.std_error));
    }
}

TEST_CASE("GBM recusa parâmetros inválidos") {
    std::mt19937_64 rng(1);
    REQUIRE_THROWS_AS(mc::simulate_gbm_path({100.0, 0.05, 0.2}, 1.0, 0, rng), std::invalid_argument);
    REQUIRE_THROWS_AS(mc::simulate_gbm_path({100.0, 0.05, -0.2}, 1.0, 10, rng), std::invalid_argument);
    REQUIRE_THROWS_AS(mc::simulate_gbm_path({-1.0, 0.05, 0.2}, 1.0, 10, rng), std::invalid_argument);
}
