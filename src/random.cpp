#include "mc/random.hpp"

#include <cmath>

namespace mc {

// Top 53 bits, the precision of a double.
double uniform01(std::mt19937_64& rng) {
    return static_cast<double>(rng() >> 11) * 0x1.0p-53;
}

// Box-Muller.
double standard_normal(std::mt19937_64& rng) {
    constexpr double kTwoPi = 6.283185307179586;
    const double u1 = 1.0 - uniform01(rng);  // in (0, 1], so the log is finite
    const double u2 = uniform01(rng);
    return std::sqrt(-2.0 * std::log(u1)) * std::cos(kTwoPi * u2);
}

}  // namespace mc
