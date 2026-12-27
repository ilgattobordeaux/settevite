#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <cmath>
#include <stdexcept>
#include <vector>

#include "mc/yield_curve.hpp"

using Catch::Matchers::WithinAbs;
using Catch::Matchers::WithinRel;

TEST_CASE("Flat-rate discounting matches a hand calculation") {
    const mc::YieldCurve curve(std::vector<double>(30, 0.03));
    REQUIRE(curve.discount(0.0) == 1.0);
    REQUIRE_THAT(100.0 * curve.discount(1), WithinAbs(97.09, 0.005));
    REQUIRE_THAT(100.0 * curve.discount(10), WithinAbs(74.41, 0.005));
    REQUIRE_THAT(100.0 * curve.discount(30), WithinAbs(41.20, 0.005));
    REQUIRE_THAT(100.0 * curve.shifted(-0.02).discount(30), WithinAbs(74.1923, 0.00005));
}

TEST_CASE("Each maturity uses its own rate") {
    const mc::YieldCurve curve({0.01, 0.02, 0.04});
    REQUIRE_THAT(curve.discount(1), WithinRel(1.0 / 1.01, 1e-12));
    REQUIRE_THAT(curve.discount(2), WithinRel(1.0 / (1.02 * 1.02), 1e-12));
    REQUIRE_THAT(curve.discount(3), WithinRel(1.0 / (1.04 * 1.04 * 1.04), 1e-12));
}

TEST_CASE("Fractional maturities are exact for a flat rate") {
    const mc::YieldCurve curve(std::vector<double>(5, 0.03));
    REQUIRE_THAT(curve.discount(0.5), WithinRel(std::pow(1.03, -0.5), 1e-12));
    REQUIRE_THAT(curve.discount(2.25), WithinRel(std::pow(1.03, -2.25), 1e-12));
}

TEST_CASE("Annuity value matches the closed formula") {
    const mc::YieldCurve curve(std::vector<double>(30, 0.03));
    const double exact = 100.0 * (1.0 - std::pow(1.03, -30)) / 0.03;
    REQUIRE_THAT(curve.present_value(std::vector<double>(30, 100.0)), WithinRel(exact, 1e-12));
}

TEST_CASE("Negative rates give discount factors above 1") {
    REQUIRE(mc::YieldCurve({-0.005}).discount(1) > 1.0);
}

TEST_CASE("Invalid curves and maturities throw") {
    REQUIRE_THROWS_AS(mc::YieldCurve(std::vector<double>{}), std::invalid_argument);
    REQUIRE_THROWS_AS(mc::YieldCurve({-1.0}), std::invalid_argument);
    const mc::YieldCurve curve({0.01, 0.02});
    REQUIRE_THROWS_AS(curve.discount(2.5), std::out_of_range);
    REQUIRE_THROWS_AS(curve.discount(-0.1), std::out_of_range);
    REQUIRE_THROWS_AS(curve.spot_rate(0), std::out_of_range);
}
