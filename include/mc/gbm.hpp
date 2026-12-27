#pragma once

#include <random>
#include <vector>

namespace mc {

struct GbmParams {
    double s0;  // price today
    double mu;  // annual drift
    double sigma;  // annual volatility
};

// Returns steps + 1 prices, starting at s0.
std::vector<double> simulate_gbm_path(const GbmParams& params, double years, int steps,
                                      std::mt19937_64& rng);

double gbm_final_price(const GbmParams& params, double years, std::mt19937_64& rng);

double gbm_exact_mean(const GbmParams& params, double years);

// Price z standard deviations away from the median, on a log scale.
double gbm_exact_quantile(const GbmParams& params, double years, double z);

}  // namespace mc
