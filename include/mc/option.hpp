#pragma once

#include <cstdint>
#include <random>

#include "mc/estimator.hpp"

namespace mc {

struct CallOption {
    double spot;
    double strike;
    double rate;  // risk-free, continuously compounded
    double sigma;
    double years;  // time to maturity
};

double black_scholes_call(const CallOption& option);

Estimate price_call(const CallOption& option, std::uint64_t n, std::mt19937_64& rng);

double sample_discounted_payoff(const CallOption& option, std::mt19937_64& rng);

}  // namespace mc
