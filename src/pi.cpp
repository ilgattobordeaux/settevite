#include "mc/pi.hpp"

namespace mc {

namespace {
// Número uniforme em [0, 1). Um double tem 53 bits de precisão, por isso ficamos com os 53 bits
// de cima dos 64 e dividimos por 2^53. Não usamos std::uniform_real_distribution porque o
// resultado dela pode mudar entre compiladores, e queremos os mesmos números em todo o lado.
double uniform01(std::mt19937_64& rng) {
    return static_cast<double>(rng() >> 11) * 0x1.0p-53;
}
}  // namespace

Estimate estimate_pi(std::uint64_t n, std::mt19937_64& rng) {
    RunningStats stats;
    for (std::uint64_t i = 0; i < n; ++i) {
        const double x = uniform01(rng);
        const double y = uniform01(rng);
        // O quarto de círculo ocupa pi/4 do quadrado. Se cada ponto valer 4 quando cai
        // dentro e 0 quando cai fora, a média dos pontos tende para 4 * pi/4 = pi.
        const bool inside = x * x + y * y <= 1.0;
        stats.add(inside ? 4.0 : 0.0);
    }
    return stats.estimate();
}

}  // namespace mc
