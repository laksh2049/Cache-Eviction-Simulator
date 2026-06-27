// =============================================================================
// FIFOCache.cpp
// =============================================================================

#include "FIFOCache.h"

FIFOCache::FIFOCache(int capacity)
    : capacity_(capacity < 1 ? 1 : capacity)
{}

// -----------------------------------------------------------------------------
// get(key)  —  O(1)
// FIFO does NOT promote on access; position is fixed at insertion time.
// -----------------------------------------------------------------------------
int FIFOCache::get(int key) {
    auto it = store_.find(key);
    if (it == store_.end()) {
        ++misses_;
        return -1;
    }
    ++hits_;
    return it->second;
}

// -----------------------------------------------------------------------------
// put(key, value)  —  O(1) amortised
// -----------------------------------------------------------------------------
void FIFOCache::put(int key, int value) {
    if (capacity_ == 0) return;

    if (store_.count(key)) {
        // Key already exists: just update the value.
        // The key's FIFO position does NOT change on update — it keeps its
        // original place in the queue.
        store_[key] = value;
        return;
    }

    // Evict oldest entry if at capacity.
    if (static_cast<int>(store_.size()) >= capacity_) {
        evictOne();
    }

    // Insert new entry.
    store_[key] = value;
    order_.push(key);
}

// -----------------------------------------------------------------------------
// reset()
// -----------------------------------------------------------------------------
void FIFOCache::reset() {
    store_.clear();
    // std::queue has no clear(); swap with an empty queue.
    std::queue<int> empty;
    std::swap(order_, empty);
    hits_   = 0;
    misses_ = 0;
}

// -----------------------------------------------------------------------------
// evictOne()  —  O(1) amortised
//
// Pop from the front of order_ until we find a key that still exists in
// store_.  Ghost entries (from earlier updates where the key was re-queued
// but the old slot wasn't removed) are discarded silently.
// -----------------------------------------------------------------------------
void FIFOCache::evictOne() {
    while (!order_.empty()) {
        int candidate = order_.front();
        order_.pop();
        if (store_.count(candidate)) {
            store_.erase(candidate);
            return;
        }
        // Ghost entry — key was updated or already evicted; just discard.
    }
}
