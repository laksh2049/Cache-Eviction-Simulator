#pragma once

// =============================================================================
// LFUCache.h  —  Least-Frequently-Used eviction policy
// -----------------------------------------------------------------------------
// DATA STRUCTURES
//   vals_     : unordered_map<key, value>
//               Direct O(1) key → value lookup.
//
//   freq_     : unordered_map<key, int>
//               Tracks how many times each key has been accessed.
//
//   buckets_  : unordered_map<frequency, list<key>>
//               Groups keys by their access count.  The list preserves
//               insertion order within a bucket so that among keys with the
//               same frequency the OLDEST one is evicted (LRU tie-breaking).
//               Front = oldest (evict first).  Back = newest.
//
//   iters_    : unordered_map<key, list<key>::iterator>
//               Points to each key's node inside its frequency bucket so we
//               can remove it in O(1) when its frequency changes.
//
//   min_freq_ : int
//               The smallest frequency that currently has at least one key.
//               Updated lazily (no linear scan needed):
//                 • On access  : if freq was min_freq_ and its bucket is now
//                               empty, min_freq_++ (because we just moved the
//                               only entry to freq+1).
//                 • On insert  : always reset to 1 (new entry starts at freq 1).
//
// WHY O(1)?
//   Every operation is a constant number of hash-map and linked-list pointer
//   operations.  std::list iterators remain valid across splice/erase of other
//   nodes; iters_ stores these stable iterators for O(1) removal from a bucket.
// =============================================================================

#include "CacheInterface.h"
#include <list>
#include <unordered_map>
#include <string>

class LFUCache : public CacheInterface {
public:
    explicit LFUCache(int capacity);

    int  get(int key)            override;
    void put(int key, int value) override;
    void reset()                 override;

    [[nodiscard]] std::string name() const override { return "LFU"; }

private:
    // -----------------------------------------------------------------------
    // incrementFreq(key)
    //   Moves `key` from its current frequency bucket to the next one (freq+1).
    //   Updates freq_, buckets_, iters_, and min_freq_ accordingly — all O(1).
    // -----------------------------------------------------------------------
    void incrementFreq(int key);

    const int capacity_;
    int       min_freq_ = 0;

    std::unordered_map<int, int>                    vals_;     // key → value
    std::unordered_map<int, int>                    freq_;     // key → frequency
    std::unordered_map<int, std::list<int>>         buckets_;  // freq → [keys]
    std::unordered_map<int, std::list<int>::iterator> iters_;  // key → iterator in bucket
};
