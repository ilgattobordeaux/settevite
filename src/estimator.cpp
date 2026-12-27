#include "mc/estimator.hpp"

#include <cmath>
#include <stdexcept>

namespace mc {

namespace {
// Numa normal, 95% da probabilidade está a menos de 1.96 desvios padrão do centro.
constexpr double kZ95 = 1.959963984540054;
}  // namespace

// Algoritmo de Welford. A alternativa óbvia (somar x e x^2 e subtrair no fim) perde precisão
// quando os dois totais são enormes e quase iguais. Aqui só se somam desvios, que são pequenos.
void RunningStats::add(double x) {
    ++n_;
    const double dev_before = x - mean_;       // desvio à média antiga
    mean_ += dev_before / static_cast<double>(n_);
    const double dev_after = x - mean_;        // desvio à média já atualizada
    sum_sq_dev_ += dev_before * dev_after;
}

Estimate RunningStats::estimate() const {
    if (n_ < 2) {
        throw std::logic_error("RunningStats: são precisas pelo menos 2 amostras");
    }
    const double n = static_cast<double>(n_);

    // Divide-se por n-1 e não por n: a média foi calculada com os mesmos dados, por isso
    // os desvios saem um pouco pequenos demais. O n-1 corrige isso (é o ddof=1 do NumPy).
    const double variance = sum_sq_dev_ / (n - 1.0);

    // s mede o espalhamento de UMA amostra; s/sqrt(n) mede o da MÉDIA de n amostras.
    const double std_error = std::sqrt(variance / n);
    const double margin = kZ95 * std_error;

    return Estimate{mean_, std_error, mean_ - margin, mean_ + margin, n_};
}

}  // namespace mc
