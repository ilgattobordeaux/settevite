#pragma once

#include <cstdint>
#include <random>

#include "mc/estimator.hpp"

namespace mc {

Estimate estimate_pi(std::uint64_t n, std::mt19937_64& rng);

}  // namespace mc
