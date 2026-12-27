#include "mc/pi.hpp"

#include "mc/random.hpp"

namespace mc {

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
