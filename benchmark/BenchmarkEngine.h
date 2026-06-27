#pragma once

// =============================================================================
// BenchmarkEngine.h
// -----------------------------------------------------------------------------
// Runs a pre-generated workload through every registered cache implementation,
// measures wall-clock time with <chrono>, computes statistics, and emits both
// a formatted console table and a CSV file.
// =============================================================================

#include <string>
#include <tuple>
#include <vector>
#include <memory>
#include "../caches/CacheInterface.h"

// One row in the results table.
struct BenchmarkResult {
    std::string algorithm;
    int         capacity;
    long long   totalOps;
    long long   hits;
    long long   misses;
    double      hitRate;     // percentage [0, 100]
    double      missRate;    // percentage [0, 100]
    double      ops;         // operations per second
    double      timeMs;      // wall-clock milliseconds
};

class BenchmarkEngine {
public:
    BenchmarkEngine() = default;

    // -------------------------------------------------------------------------
    // run()
    //   Executes `workload` against `cache` and returns a populated result row.
    //   `cache` is reset before execution so stats are clean.
    // -------------------------------------------------------------------------
    [[nodiscard]]
    BenchmarkResult run(
        CacheInterface& cache,
        int capacity,
        const std::vector<std::tuple<std::string, int, int>>& workload) const;

    // -------------------------------------------------------------------------
    // printTable()
    //   Writes a formatted results table to stdout.
    // -------------------------------------------------------------------------
    static void printTable(const std::vector<BenchmarkResult>& results);

    // -------------------------------------------------------------------------
    // exportCSV()
    //   Writes results to `filename` in CSV format.
    //   Columns: Algorithm, Capacity, HitRate, MissRate, OPS, TimeMs
    // -------------------------------------------------------------------------
    static void exportCSV(const std::vector<BenchmarkResult>& results,
                          const std::string& filename = "results.csv");
};
