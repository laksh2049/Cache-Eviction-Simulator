#pragma once

// =============================================================================
// WorkloadGenerator.h
// -----------------------------------------------------------------------------
// Generates synthetic cache workloads that mimic real-world access patterns.
//
// Each operation is represented as:
//   tuple<string, int, int>  →  (opType, key, value)
//   where opType is "PUT" or "GET" and value is 0 for GET operations.
//
// DISTRIBUTION
//   Real caches see a highly skewed "hot-key" distribution (Zipfian law):
//   a small fraction of keys receives the vast majority of accesses.
//
//   We approximate Zipf with a two-tier model (the 80/20 rule):
//     - 20 % of the key space is designated "hot"
//     - Hot keys receive 80 % of GET traffic
//     - Cold keys receive the remaining 20 % of GET traffic
//
//   This is cheaper to compute than a true Zipf series (no harmonic-sum
//   table needed) while producing qualitatively similar hit-rate behaviour.
//
// WORKLOAD SHAPE
//   ~30 % of operations are PUTs (writes), ~70 % are GETs (reads).
//   PUTs are distributed uniformly over the full key space.
// =============================================================================

#include <string>
#include <tuple>
#include <vector>
#include <random>

class WorkloadGenerator {
public:
    // -------------------------------------------------------------------------
    // Constructor
    //   totalOps   — number of operations to generate
    //   keySpace   — total distinct keys available (default: 1000)
    //   seed       — RNG seed; fixed seed gives reproducible workloads
    // -------------------------------------------------------------------------
    explicit WorkloadGenerator(int totalOps,
                               int keySpace = 1000,
                               unsigned int seed = 42);

    // -------------------------------------------------------------------------
    // generate()
    //   Returns the operation sequence.  Each call regenerates from scratch.
    // -------------------------------------------------------------------------
    [[nodiscard]]
    std::vector<std::tuple<std::string, int, int>> generate() const;

    // Accessors
    [[nodiscard]] int totalOps()  const { return totalOps_;  }
    [[nodiscard]] int keySpace()  const { return keySpace_;  }

private:
    int          totalOps_;
    int          keySpace_;
    unsigned int seed_;

    // -----------------------------------------------------------------------
    // pickSkewedKey(rng, hotBoundary)
    //   Returns a key sampled from a skewed distribution:
    //     80 % chance → key in [0, hotBoundary)   (the "hot" zone)
    //     20 % chance → key in [hotBoundary, keySpace_) (the "cold" zone)
    // -----------------------------------------------------------------------
    [[nodiscard]]
    int pickSkewedKey(std::mt19937& rng, int hotBoundary) const;
};
