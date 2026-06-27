// =============================================================================
// WorkloadGenerator.cpp
// =============================================================================

#include "WorkloadGenerator.h"
#include <stdexcept>

WorkloadGenerator::WorkloadGenerator(int totalOps, int keySpace, unsigned int seed)
    : totalOps_(totalOps)
    , keySpace_(keySpace)
    , seed_(seed)
{
    if (totalOps_  <= 0) throw std::invalid_argument("totalOps must be > 0");
    if (keySpace_  <= 0) throw std::invalid_argument("keySpace must be > 0");
}

// -----------------------------------------------------------------------------
// generate()
// -----------------------------------------------------------------------------
std::vector<std::tuple<std::string, int, int>>
WorkloadGenerator::generate() const
{
    std::vector<std::tuple<std::string, int, int>> ops;
    ops.reserve(totalOps_);

    // Seed the RNG deterministically so benchmarks are reproducible.
    std::mt19937 rng(seed_);

    // Boundary between hot (20 % of keys) and cold (80 % of keys).
    const int hotBoundary = std::max(1, keySpace_ / 5);

    // Distributions used during generation.
    std::uniform_real_distribution<double> opDist(0.0, 1.0);  // op-type selector
    std::uniform_int_distribution<int>     valDist(1, 10000);  // PUT values
    std::uniform_int_distribution<int>     keyDist(0, keySpace_ - 1); // uniform key

    for (int i = 0; i < totalOps_; ++i) {
        double roll = opDist(rng);

        if (roll < 0.30) {
            // ── PUT (30 % of ops) ────────────────────────────────────────────
            // Writes are uniformly distributed so we populate both hot and cold
            // regions of the key space.
            int key = keyDist(rng);
            int val = valDist(rng);
            ops.emplace_back("PUT", key, val);
        } else {
            // ── GET (70 % of ops) ────────────────────────────────────────────
            int key = pickSkewedKey(rng, hotBoundary);
            ops.emplace_back("GET", key, 0);
        }
    }

    return ops;
}

// -----------------------------------------------------------------------------
// pickSkewedKey()
// -----------------------------------------------------------------------------
int WorkloadGenerator::pickSkewedKey(std::mt19937& rng, int hotBoundary) const
{
    // 80 % of GETs target the hot zone (first 20 % of keys).
    std::uniform_real_distribution<double> zoneDist(0.0, 1.0);
    bool hot = (zoneDist(rng) < 0.80);

    if (hot) {
        std::uniform_int_distribution<int> hotDist(0, hotBoundary - 1);
        return hotDist(rng);
    } else {
        // Cold zone: remaining 80 % of the key space.
        int coldStart = hotBoundary;
        int coldEnd   = keySpace_ - 1;
        if (coldStart > coldEnd) {
            // Edge case: entire key space is "hot" (very small keySpace).
            std::uniform_int_distribution<int> fallback(0, keySpace_ - 1);
            return fallback(rng);
        }
        std::uniform_int_distribution<int> coldDist(coldStart, coldEnd);
        return coldDist(rng);
    }
}
