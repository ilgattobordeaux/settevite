// Estimador de Monte Carlo: média, erro padrão e intervalo de confiança.
// É código da biblioteca: todas as missões seguintes o vão reutilizar.
#pragma once

#include <cstdint>

namespace mc {

// Resultado de uma simulação. Nunca devolvemos só a média: sem o erro, não se sabe quanto ela vale.
struct Estimate {
    double mean;           // a estimativa
    double std_error;      // s / sqrt(n): erro típico da média
    double ci_low;         // limites do intervalo de confiança a 95%
    double ci_high;
    std::uint64_t n;       // nº de amostras

    bool contains(double value) const { return ci_low <= value && value <= ci_high; }
};

// Recebe amostras uma a uma e mantém a média e a variância atualizadas.
// Não guarda as amostras: 1 milhão ou 1 bilião de pontos gastam a mesma memória.
class RunningStats {
public:
    void add(double x);
    Estimate estimate() const;   // precisa de pelo menos 2 amostras

private:
    std::uint64_t n_ = 0;
    double mean_ = 0.0;
    double sum_sq_dev_ = 0.0;    // soma de (x_i - média)^2
};

}  // namespace mc
