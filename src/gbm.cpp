#include "mc/gbm.hpp"

#include <cmath>
#include <stdexcept>

#include "mc/random.hpp"

namespace mc {

std::vector<double> simulate_gbm_path(const GbmParams& params, double years, int steps,
                                      std::mt19937_64& rng) {
    if (params.s0 <= 0.0 || params.sigma < 0.0 || years <= 0.0 || steps < 1) {
        throw std::invalid_argument("simulate_gbm_path: parâmetros inválidos");
    }
    const double dt = years / steps;

    const double drift = (params.mu - 0.5 * params.sigma * params.sigma) * dt;
    const double shock_size = params.sigma * std::sqrt(dt);

    std::vector<double> path;
    path.reserve(steps + 1);
    path.push_back(params.s0);
    // The step is exact for GBM, so its size adds no bias.
    // [snippet]
    for (int day = 0; day < steps; ++day) {
        const double shock = shock_size * standard_normal(rng);
        path.push_back(path.back() * std::exp(drift + shock));
    }
    // [/snippet]
    return path;
}

double gbm_final_price(const GbmParams& params, double years, std::mt19937_64& rng) {
    return gbm_exact_quantile(params, years, standard_normal(rng));
}

double gbm_exact_mean(const GbmParams& params, double years) {
    return params.s0 * std::exp(params.mu * years);
}

double gbm_exact_quantile(const GbmParams& params, double years, double z) {
    return params.s0 * std::exp((params.mu - 0.5 * params.sigma * params.sigma) * years +
                                params.sigma * std::sqrt(years) * z);
}

}  // namespace mc
