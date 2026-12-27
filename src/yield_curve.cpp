#include "mc/yield_curve.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace mc {

YieldCurve::YieldCurve(std::vector<double> spot_rates) : spot_rates_(std::move(spot_rates)) {
    if (spot_rates_.empty()) {
        throw std::invalid_argument("YieldCurve: a curva está vazia");
    }
    log_discounts_.push_back(0.0);   // hoje, 1 euro vale 1 euro: log(1) = 0
    for (int years = 1; years <= max_maturity(); ++years) {
        const double rate = spot_rates_[years - 1];
        // Taxas negativas são válidas (a zona euro já as teve). Só -100% ou menos é impossível.
        if (!(rate > -1.0)) {
            throw std::invalid_argument("YieldCurve: taxa inválida");
        }
        // Fator de desconto = 1 / (1 + taxa)^anos. Em logaritmo: -anos * log(1 + taxa).
        log_discounts_.push_back(-years * std::log1p(rate));
    }
}

double YieldCurve::spot_rate(int years) const {
    if (years < 1 || years > max_maturity()) {
        throw std::out_of_range("YieldCurve: prazo fora da curva");
    }
    return spot_rates_[years - 1];
}

double YieldCurve::discount(double years) const {
    // Fora da curva damos erro em vez de inventar uma taxa.
    if (!(years >= 0.0 && years <= max_maturity())) {
        throw std::out_of_range("YieldCurve: prazo fora da curva");
    }
    const int before = static_cast<int>(years);   // ano inteiro imediatamente antes
    if (before == max_maturity()) return std::exp(log_discounts_[before]);

    // Entre dois anos, liga-se os logaritmos por uma reta. Equivale a supor que o juro
    // é constante dentro desse ano, e garante um fator sempre positivo.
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
