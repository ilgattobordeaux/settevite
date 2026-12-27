// Números aleatórios reprodutíveis: a mesma seed dá a mesma sequência.
//
// Não usamos as distribuições da biblioteca standard (std::uniform_real_distribution,
// std::normal_distribution) porque o algoritmo delas muda de compilador para compilador.
#pragma once

#include <random>

namespace mc {

// Número uniforme em [0, 1).
double uniform01(std::mt19937_64& rng);

// Número de uma normal com média 0 e desvio padrão 1.
double standard_normal(std::mt19937_64& rng);

}  // namespace mc
