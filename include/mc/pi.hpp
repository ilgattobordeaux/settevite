// Estimativa de pi por Monte Carlo (Missão 1). Versão C++ de learning/passo0_pi.py.
#pragma once

#include <cstdint>
#include <random>

#include "mc/estimator.hpp"

namespace mc {

// O gerador entra por referência: quem chama escolhe a seed, e chamadas seguidas
// continuam a mesma sequência em vez de repetirem os mesmos números.
Estimate estimate_pi(std::uint64_t n, std::mt19937_64& rng);

}  // namespace mc
