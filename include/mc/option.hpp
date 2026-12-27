// Preço de uma call europeia: o direito de comprar uma ação a um preço fixo numa data futura.
#pragma once

#include <cstdint>
#include <random>

#include "mc/estimator.hpp"

namespace mc {

struct CallOption {
    double spot;     // preço da ação hoje
    double strike;   // preço a que se pode comprar (K)
    double rate;     // taxa de juro sem risco, contínua (0.05 = 5%)
    double sigma;    // volatilidade por ano
    double years;    // prazo
};

// Preço exato, pela fórmula de Black-Scholes. Serve para verificar a simulação.
double black_scholes_call(const CallOption& option);

// Preço por simulação de n futuros, com erro padrão e intervalo de confiança.
Estimate price_call(const CallOption& option, std::uint64_t n, std::mt19937_64& rng);

// Um só futuro: o ganho da call já descontado para hoje. price_call faz a média de muitos destes.
double sample_discounted_payoff(const CallOption& option, std::mt19937_64& rng);

}  // namespace mc
