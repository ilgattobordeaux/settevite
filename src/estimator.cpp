#include "mc/estimator.hpp"

#include <cmath>
#include <stdexcept>

namespace mc {

namespace {
constexpr double kZ95 = 1.959963984540054;
}  // namespace

// Welford's algorithm, which avoids subtracting two large, nearly equal sums.
void RunningStats::add(double x) {
    ++n_;
    const double dev_before = x - mean_;
    mean_ += dev_before / static_cast<double>(n_);
    const double dev_after = x - mean_;
    sum_sq_dev_ += dev_before * dev_after;
}

Estimate RunningStats::estimate() const {
    if (n_ < 2) {
        throw std::logic_error("RunningStats: são precisas pelo menos 2 amostras");
    }
    const double n = static_cast<double>(n_);

    const double variance = sum_sq_dev_ / (n - 1.0);

    const double std_error = std::sqrt(variance / n);
    const double margin = kZ95 * std_error;

    return Estimate{mean_, std_error, mean_ - margin, mean_ + margin, n_};
}

}  // namespace mc
