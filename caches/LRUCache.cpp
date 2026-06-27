// =============================================================================
// LRUCache.cpp
// =============================================================================

#include "LRUCache.h"

LRUCache::LRUCache(int capacity)
    : capacity_(capacity < 1 ? 1 : capacity)   // guard against zero/negative
{}

// -----------------------------------------------------------------------------
// get(key)  —  O(1)
// -----------------------------------------------------------------------------
int LRUCache::get(int key) {
    auto it = map_.find(key);
    if (it == map_.end()) {
        ++misses_;
        return -1;   // cache miss
    }
    // Move the accessed node to the front (MRU position).
    touch(it->second);
    ++hits_;
    return it->second->second;   // list node's value field
}

// -----------------------------------------------------------------------------
// put(key, value)  —  O(1) amortised
// -----------------------------------------------------------------------------
void LRUCache::put(int key, int value) {
    if (capacity_ == 0) return;

    auto it = map_.find(key);
    if (it != map_.end()) {
        // Key already cached: update value and mark as MRU.
        it->second->second = value;
        touch(it->second);
        return;
    }

    // Evict LRU entry when at capacity.
    if (static_cast<int>(list_.size()) >= capacity_) {
        // Back of list is the least-recently-used entry.
        int lru_key = list_.back().first;
        list_.pop_back();             // O(1)
        map_.erase(lru_key);         // O(1) amortised
    }

    // Insert new entry at the front (MRU position).
    list_.emplace_front(key, value);  // O(1)
    map_[key] = list_.begin();        // store iterator; stays valid until erasure
}

// -----------------------------------------------------------------------------
// reset()  —  clear all state for re-use between benchmark runs
// -----------------------------------------------------------------------------
void LRUCache::reset() {
    list_.clear();
    map_.clear();
    hits_   = 0;
    misses_ = 0;
}

// -----------------------------------------------------------------------------
// touch(it)  —  move node to the MRU (front) position in O(1)
//
// std::list::splice(pos, list, it) re-links the node pointed to by `it`
// so that it appears just before `pos`, WITHOUT copying or allocating memory.
// The iterator `it` remains valid after this call — only its position
// within the list changes.
// -----------------------------------------------------------------------------
void LRUCache::touch(std::list<std::pair<int,int>>::iterator it) {
    if (it != list_.begin()) {
        list_.splice(list_.begin(), list_, it);
    }
}
