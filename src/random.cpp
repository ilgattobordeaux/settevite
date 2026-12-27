#include "mc/random.hpp"

#include <cmath>

namespace mc {

// Um double tem 53 bits de precisão, por isso ficamos com os 53 bits de cima dos 64
// e dividimos por 2^53.
double uniform01(std::mt19937_64& rng) {
    return static_cast<double>(rng() >> 11) * 0x1.0p-53;
}

// Box-Muller: transforma dois números uniformes num número normal.
// Imagina um ponto num alvo: u1 decide a distância ao centro e u2 decide o ângulo.
double standard_normal(std::mt19937_64& rng) {
    constexpr double kTwoPi = 6.283185307179586;
    const double u1 = 1.0 - uniform01(rng);   // em (0, 1], para nunca calcular log(0)
    const double u2 = uniform01(rng);
    return std::sqrt(-2.0 * std::log(u1)) * std::cos(kTwoPi * u2);
}

}  // namespace mc
