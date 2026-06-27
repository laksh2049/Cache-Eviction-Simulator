// =============================================================================
// main.cpp  —  Cache Eviction Simulator
// =============================================================================
//
// Orchestrates the full benchmark pipeline:
//   1. Generate a 100,000-operation skewed workload.
//   2. For each cache capacity in {50, 100, 200, 500}:
//        Run LRU, LFU, and FIFO against the SAME workload.
//   3. Print a formatted table and export results.csv.
// =============================================================================

#include <iostream>
#include <vector>
#include <memory>

#include "caches/LRUCache.h"
#include "caches/LFUCache.h"
#include "caches/FIFOCache.h"
#include "workload/WorkloadGenerator.h"
#include "benchmark/BenchmarkEngine.h"

int main()
{
    // ── Configuration ────────────────────────────────────────────────────────
    constexpr int TOTAL_OPS  = 100'000;
    constexpr int KEY_SPACE  = 1'000;   // distinct keys in the universe
    const std::vector<int> capacities = {50, 100, 200, 500};

    // ── Generate workload (once; reused across all runs) ─────────────────────
    std::cout << "Generating workload: " << TOTAL_OPS
              << " operations over a key space of " << KEY_SPACE << " keys …\n";

    WorkloadGenerator generator(TOTAL_OPS, KEY_SPACE, /*seed=*/42);
    const auto workload = generator.generate();

    std::cout << "Workload ready (" << workload.size() << " ops).\n"
              << "Running benchmarks …\n";

    // ── Instantiate caches ───────────────────────────────────────────────────
    // Capacity is set later per-run via reset() + a capacity constructor arg,
    // but since capacity is fixed at construction we re-create each cache for
    // every capacity level.

    BenchmarkEngine engine;
    std::vector<BenchmarkResult> allResults;

    for (int cap : capacities) {
        // Create fresh instances for this capacity.
        LRUCache  lru(cap);
        LFUCache  lfu(cap);
        FIFOCache fifo(cap);

        // Run each policy against the identical workload.
        allResults.push_back(engine.run(lru,  cap, workload));
        allResults.push_back(engine.run(lfu,  cap, workload));
        allResults.push_back(engine.run(fifo, cap, workload));

        // Blank line between capacity groups in the raw progress output.
        std::cout << "  Capacity " << cap << " done.\n";
    }

    // ── Output ───────────────────────────────────────────────────────────────
    BenchmarkEngine::printTable(allResults);
    BenchmarkEngine::exportCSV(allResults, "results.csv");

    return 0;
}
