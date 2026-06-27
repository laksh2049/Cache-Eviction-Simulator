#pragma once

// =============================================================================
// CacheInterface.h
// -----------------------------------------------------------------------------
// Abstract base class that every cache policy must implement.
// Using a pure-virtual interface lets the BenchmarkEngine hold pointers to
// any cache type through a single, uniform API.
// =============================================================================

#include <string>

class CacheInterface {
public:
    // -------------------------------------------------------------------------
    // get(key)
    //   Returns the cached value if key exists (a "hit"), otherwise -1 (a
    //   "miss").  Must also update internal hit/miss counters.
    // -------------------------------------------------------------------------
    virtual int  get(int key) = 0;

    // -------------------------------------------------------------------------
    // put(key, value)
    //   Inserts or updates the key-value pair.  When the cache is full the
    //   implementation must evict one entry according to its own policy before
    //   inserting the new one.
    // -------------------------------------------------------------------------
    virtual void put(int key, int value) = 0;

    // -------------------------------------------------------------------------
    // reset()
    //   Clears all entries and resets hit/miss counters so the same cache
    //   object can be reused across benchmark runs without re-allocation.
    // -------------------------------------------------------------------------
    virtual void reset() = 0;

    // Stat accessors — implemented once here so subclasses don't repeat them.
    [[nodiscard]] long long getHits()   const { return hits_;   }
    [[nodiscard]] long long getMisses() const { return misses_; }
    [[nodiscard]] long long getTotal()  const { return hits_ + misses_; }

    // Human-readable policy name used in benchmark output.
    [[nodiscard]] virtual std::string name() const = 0;

    virtual ~CacheInterface() = default;

protected:
    // Subclasses increment these directly; the base class exposes them read-only.
    long long hits_   = 0;
    long long misses_ = 0;
};
