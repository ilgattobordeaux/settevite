// Own implementations: the std distributions give different numbers on different compilers.
#pragma once

#include <random>

namespace mc {

// Uniform in [0, 1).
double uniform01(std::mt19937_64& rng);

double standard_normal(std::mt19937_64& rng);

}  // namespace mc
