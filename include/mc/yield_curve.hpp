#pragma once

#include <vector>

namespace mc {

class YieldCurve {
public:
    // spot_rates[i] is the annual rate for a maturity of i + 1 years.
    explicit YieldCurve(std::vector<double> spot_rates);

    int max_maturity() const { return static_cast<int>(spot_rates_.size()); }

    double spot_rate(int years) const;

    // Log-linear between whole years. Throws beyond the last maturity.
    double discount(double years) const;

    // payments[i] is due in i + 1 years.
    double present_value(const std::vector<double>& payments) const;

    YieldCurve shifted(double amount) const;

private:
    std::vector<double> spot_rates_;
    std::vector<double> log_discounts_;
};

}  // namespace mc
