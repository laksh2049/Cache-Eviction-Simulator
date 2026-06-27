// =============================================================================
// LFUCache.cpp
// =============================================================================

#include "LFUCache.h"

LFUCache::LFUCache(int capacity)
    : capacity_(capacity < 1 ? 1 : capacity)
{}

// -----------------------------------------------------------------------------
// get(key)  —  O(1)
// -----------------------------------------------------------------------------
int LFUCache::get(int key) {
    auto it = vals_.find(key);
    if (it == vals_.end()) {
        ++misses_;
        return -1;
    }
    // Promote key to the next frequency bucket.
    incrementFreq(key);
    ++hits_;
    return vals_[key];
}

// -----------------------------------------------------------------------------
// put(key, value)  —  O(1) amortised
// -----------------------------------------------------------------------------
void LFUCache::put(int key, int value) {
    if (capacity_ == 0) return;

    if (vals_.count(key)) {
        // Key exists: update value and promote frequency.
        vals_[key] = value;
        incrementFreq(key);
        return;
    }

    // Evict when at capacity.
    if (static_cast<int>(vals_.size()) >= capacity_) {
        // The LFU entry is at the FRONT of the min_freq_ bucket (oldest among
        // the least-frequent keys).
        auto& lfu_bucket = buckets_[min_freq_];
        int evict_key    = lfu_bucket.front();
        lfu_bucket.pop_front();          // O(1)

        vals_.erase(evict_key);          // O(1) amortised
        freq_.erase(evict_key);          // O(1) amortised
        iters_.erase(evict_key);         // O(1) amortised
    }

    // Insert new entry: frequency starts at 1, min_freq_ resets to 1.
    vals_[key]  = value;
    freq_[key]  = 1;
    min_freq_   = 1;

    // Place key at the BACK of the frequency-1 bucket (newest among freq-1).
    buckets_[1].push_back(key);          // O(1)
    iters_[key] = std::prev(buckets_[1].end()); // iterator to the node just added
}

// -----------------------------------------------------------------------------
// reset()
// -----------------------------------------------------------------------------
void LFUCache::reset() {
    vals_.clear();
    freq_.clear();
    buckets_.clear();
    iters_.clear();
    min_freq_ = 0;
    hits_     = 0;
    misses_   = 0;
}

// -----------------------------------------------------------------------------
// incrementFreq(key)  —  O(1)
//
// Steps:
//  1. Read current frequency f from freq_[key].
//  2. Use iters_[key] to erase the node from buckets_[f] in O(1).
//  3. If buckets_[f] is now empty AND f == min_freq_, bump min_freq_++
//     because no key remains at that frequency.
//  4. Increment freq_[key] to f+1.
//  5. Push key onto the back of buckets_[f+1] and record the new iterator.
// -----------------------------------------------------------------------------
void LFUCache::incrementFreq(int key) {
    int f = freq_[key];

    // Remove key from its current frequency bucket using the stored iterator.
    buckets_[f].erase(iters_[key]);   // O(1) — iterator erasure in std::list

    // If this bucket is now empty and it was the minimum, advance min_freq_.
    if (buckets_[f].empty() && f == min_freq_) {
        ++min_freq_;
    }

    // Place key in the next frequency bucket.
    int new_f   = f + 1;
    freq_[key]  = new_f;
    buckets_[new_f].push_back(key);
    iters_[key] = std::prev(buckets_[new_f].end());
}
