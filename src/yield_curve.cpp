#include "mc/yield_curve.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace mc {

YieldCurve::YieldCurve(std::vector<double> spot_rates) : spot_rates_(std::move(spot_rates)) {
    if (spot_rates_.empty()) {
        throw std::invalid_argument("YieldCurve: the curve is empty");
    }
    log_discounts_.push_back(0.0);
    for (int years = 1; years <= max_maturity(); ++years) {
        const double rate = spot_rates_[years - 1];
        if (!(rate > -1.0)) {
            throw std::invalid_argument("YieldCurve: invalid rate");
        }
        log_discounts_.push_back(-years * std::log1p(rate));
    }
}

double YieldCurve::spot_rate(int years) const {
    if (years < 1 || years > max_maturity()) {
        throw std::out_of_range("YieldCurve: maturity outside the curve");
    }
    return spot_rates_[years - 1];
}

double YieldCurve::discount(double years) const {
    if (!(years >= 0.0 && years <= max_maturity())) {
        throw std::out_of_range("YieldCurve: maturity outside the curve");
    }
    const int before = static_cast<int>(years);
    if (before == max_maturity()) return std::exp(log_discounts_[before]);

    const double weight = years - before;
    return std::exp((1.0 - weight) * log_discounts_[before] + weight * log_discounts_[before + 1]);
}

double YieldCurve::present_value(const std::vector<double>& payments) const {
    double total = 0.0;
    for (std::size_t i = 0; i < payments.size(); ++i) {
        total += payments[i] * discount(static_cast<double>(i + 1));
    }
    return total;
}

YieldCurve YieldCurve::shifted(double amount) const {
    std::vector<double> rates = spot_rates_;
    for (double& rate : rates) rate += amount;
    return YieldCurve(std::move(rates));
}

}  // namespace mc
