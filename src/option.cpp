#include "mc/option.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

#include "mc/gbm.hpp"

namespace mc {

namespace {

void check(const CallOption& o) {
    if (!(o.spot > 0.0 && o.strike > 0.0 && o.sigma > 0.0 && o.years > 0.0)) {
        throw std::invalid_argument("CallOption: preço, strike, volatilidade e prazo têm de ser positivos");
    }
}

double normal_cdf(double x) { return 0.5 * std::erfc(-x / std::sqrt(2.0)); }

}  // namespace

double black_scholes_call(const CallOption& o) {
    check(o);
    const double vol = o.sigma * std::sqrt(o.years);
    const double d1 = (std::log(o.spot / o.strike) + (o.rate + 0.5 * o.sigma * o.sigma) * o.years) / vol;
    const double d2 = d1 - vol;
    return o.spot * normal_cdf(d1) - o.strike * std::exp(-o.rate * o.years) * normal_cdf(d2);
}

double sample_discounted_payoff(const CallOption& o, std::mt19937_64& rng) {
    // Risk-neutral pricing: the stock grows at the risk-free rate.
    const GbmParams risk_neutral{o.spot, o.rate, o.sigma};
    const double final_price = gbm_final_price(risk_neutral, o.years, rng);

    const double payoff = std::max(final_price - o.strike, 0.0);
    return std::exp(-o.rate * o.years) * payoff;
}

Estimate price_call(const CallOption& option, std::uint64_t n, std::mt19937_64& rng) {
    check(option);
    RunningStats stats;
    for (std::uint64_t i = 0; i < n; ++i) stats.add(sample_discounted_payoff(option, rng));
    return stats.estimate();
}

}  // namespace mc
