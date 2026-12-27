#pragma once

#include <cstdint>

namespace mc {

// Sample mean with its standard error and 95% confidence interval.
struct Estimate {
    double mean;
    double std_error;
    double ci_low;
    double ci_high;
    std::uint64_t n;

    bool contains(double value) const { return ci_low <= value && value <= ci_high; }
};

// Running mean and variance. Samples are not stored.
class RunningStats {
public:
    void add(double x);
    Estimate estimate() const;  // needs at least 2 samples

private:
    std::uint64_t n_ = 0;
    double mean_ = 0.0;
    double sum_sq_dev_ = 0.0;
};

}  // namespace mc
