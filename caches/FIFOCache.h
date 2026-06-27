#pragma once

// =============================================================================
// FIFOCache.h  —  First-In, First-Out eviction policy
// -----------------------------------------------------------------------------
// DATA STRUCTURES
//   store_   : unordered_map<key, value>  —  O(1) lookup / insert / erase
//   order_   : queue<key>                 —  preserves insertion order
//
// WHY O(1)?
//   Eviction always removes the key at the FRONT of order_ (the oldest
//   insertion), which is a queue pop → O(1).  However, because std::queue
//   does not provide O(1) membership testing, a key that has been updated
//   (re-inserted) may appear MORE THAN ONCE in order_.  We handle this with
//   a "lazy deletion" strategy: when we pop the front of order_ and find the
//   key is no longer in store_, we simply discard it and pop again until we
//   find a valid key.  In the worst case this scans multiple ghost entries,
//   but each ghost is produced exactly once (on re-insertion) and consumed
//   exactly once (on eviction), so the amortised cost per operation is O(1).
// =============================================================================

#include "CacheInterface.h"
#include <queue>
#include <unordered_map>
#include <string>

class FIFOCache : public CacheInterface {
public:
    explicit FIFOCache(int capacity);

    int  get(int key)            override;
    void put(int key, int value) override;
    void reset()                 override;

    [[nodiscard]] std::string name() const override { return "FIFO"; }

private:
    // -----------------------------------------------------------------------
    // evictOne()
    //   Pops the front of order_, skipping ghost keys (keys that were re-
    //   inserted and whose old queue entry is now stale) until a live key is
    //   found and removed from store_.
    // -----------------------------------------------------------------------
    void evictOne();

    const int capacity_;

    std::unordered_map<int, int> store_;   // key → value
    std::queue<int>              order_;   // insertion-ordered key queue
};
