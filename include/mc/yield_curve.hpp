// Curva de juros: diz quanto vale hoje dinheiro recebido no futuro.
#pragma once

#include <vector>

namespace mc {

class YieldCurve {
public:
    // spot_rates[0] é a taxa anual para 1 ano, spot_rates[1] para 2 anos, etc. (0.03 = 3%).
    explicit YieldCurve(std::vector<double> spot_rates);

    // Prazo mais longo da curva, em anos.
    int max_maturity() const { return static_cast<int>(spot_rates_.size()); }

    // Taxa anual para um prazo inteiro, de 1 a max_maturity().
    double spot_rate(int years) const;

    // Fator de desconto: quanto vale hoje 1 euro recebido daqui a `years` anos.
    // Aceita prazos não inteiros, de 0 a max_maturity().
    double discount(double years) const;

    // Valor de hoje de uma série de pagamentos: payments[0] daqui a 1 ano, payments[1] a 2, etc.
    double present_value(const std::vector<double>& payments) const;

    // Cópia da curva com todas as taxas deslocadas (-0.01 = menos 1 ponto percentual).
    YieldCurve shifted(double amount) const;

private:
    std::vector<double> spot_rates_;
    std::vector<double> log_discounts_;   // logaritmo do fator para 0, 1, 2, ... anos
};

}  // namespace mc
