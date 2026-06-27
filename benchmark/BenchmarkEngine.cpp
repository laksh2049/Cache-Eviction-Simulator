// =============================================================================
// BenchmarkEngine.cpp
// =============================================================================

#include "BenchmarkEngine.h"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
BenchmarkResult BenchmarkEngine::run(
    CacheInterface& cache,
    int capacity,
    const std::vector<std::tuple<std::string, int, int>>& workload) const
{
    if (workload.empty()) throw std::invalid_argument("Workload must not be empty");

    // Clear any previous state so we measure only this run.
    cache.reset();

    // ── Timed execution ──────────────────────────────────────────────────────
    const auto t0 = std::chrono::high_resolution_clock::now();

    for (const auto& [opType, key, value] : workload) {
        if (opType == "PUT") {
            cache.put(key, value);
        } else {
            cache.get(key);    // return value intentionally discarded here
        }
    }

    const auto t1 = std::chrono::high_resolution_clock::now();
    // ─────────────────────────────────────────────────────────────────────────

    const double timeMs = std::chrono::duration<double, std::milli>(t1 - t0).count();

    const long long hits    = cache.getHits();
    const long long misses  = cache.getMisses();
    const long long total   = hits + misses;   // only GET ops contribute
    const long long allOps  = static_cast<long long>(workload.size());

    const double hitRate  = (total > 0) ? 100.0 * hits   / total : 0.0;
    const double missRate = (total > 0) ? 100.0 * misses / total : 0.0;
    const double opsPerSec = (timeMs > 0.0) ? allOps / (timeMs / 1000.0) : 0.0;

    return BenchmarkResult{
        cache.name(),
        capacity,
        allOps,
        hits,
        misses,
        hitRate,
        missRate,
        opsPerSec,
        timeMs
    };
}

// -----------------------------------------------------------------------------
// printTable()
// -----------------------------------------------------------------------------
void BenchmarkEngine::printTable(const std::vector<BenchmarkResult>& results)
{
    if (results.empty()) {
        std::cout << "(no results to display)\n";
        return;
    }

    // Column widths.
    constexpr int W_ALG  = 8;
    constexpr int W_CAP  = 10;
    constexpr int W_OPS  = 12;
    constexpr int W_HITS = 12;
    constexpr int W_MISS = 12;
    constexpr int W_HR   = 12;
    constexpr int W_MR   = 12;
    constexpr int W_OPSS = 18;
    constexpr int W_TIME = 12;
    constexpr int TOTAL  = W_ALG + W_CAP + W_OPS + W_HITS + W_MISS +
                           W_HR  + W_MR  + W_OPSS + W_TIME + 9; // separators

    const std::string separator(TOTAL, '-');

    std::cout << "\n" << separator << "\n";
    std::cout << std::left
              << std::setw(W_ALG)  << "Algo"
              << std::setw(W_CAP)  << "Capacity"
              << std::setw(W_OPS)  << "TotalOps"
              << std::setw(W_HITS) << "Hits"
              << std::setw(W_MISS) << "Misses"
              << std::setw(W_HR)   << "HitRate%"
              << std::setw(W_MR)   << "MissRate%"
              << std::setw(W_OPSS) << "OPS"
              << std::setw(W_TIME) << "Time(ms)"
              << "\n" << separator << "\n";

    for (const auto& r : results) {
        std::cout << std::left
                  << std::setw(W_ALG)  << r.algorithm
                  << std::setw(W_CAP)  << r.capacity
                  << std::setw(W_OPS)  << r.totalOps
                  << std::setw(W_HITS) << r.hits
                  << std::setw(W_MISS) << r.misses
                  << std::fixed << std::setprecision(2)
                  << std::setw(W_HR)   << r.hitRate
                  << std::setw(W_MR)   << r.missRate
                  << std::setprecision(0)
                  << std::setw(W_OPSS) << r.ops
                  << std::setprecision(3)
                  << std::setw(W_TIME) << r.timeMs
                  << "\n";
    }

    std::cout << separator << "\n\n";
}

// -----------------------------------------------------------------------------
// exportCSV()
// -----------------------------------------------------------------------------
void BenchmarkEngine::exportCSV(const std::vector<BenchmarkResult>& results,
                                const std::string& filename)
{
    std::ofstream ofs(filename);
    if (!ofs.is_open()) {
        throw std::runtime_error("Cannot open file for writing: " + filename);
    }

    // Header row.
    ofs << "Algorithm,Capacity,TotalOps,Hits,Misses,HitRate,MissRate,OPS,TimeMs\n";

    ofs << std::fixed << std::setprecision(4);
    for (const auto& r : results) {
        ofs << r.algorithm << ","
            << r.capacity  << ","
            << r.totalOps  << ","
            << r.hits      << ","
            << r.misses    << ","
            << r.hitRate   << ","
            << r.missRate  << ","
            << std::setprecision(0) << r.ops << ","
            << std::setprecision(3) << r.timeMs
            << "\n";
    }

    std::cout << "Results exported to: " << filename << "\n";
}
