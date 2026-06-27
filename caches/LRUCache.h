#pragma once

// =============================================================================
// LRUCache.h  —  Least-Recently-Used eviction policy
// -----------------------------------------------------------------------------
// DATA STRUCTURES
//   list_   : std::list<pair<key,value>>
//             The front of the list is the MRU (most-recently-used) end.
//             The back  of the list is the LRU (least-recently-used) end.
//             Eviction always pops from the back.
//
//   map_    : std::unordered_map<key, list_iterator>
//             Maps every cached key to its node in list_.
//
// WHY O(1)?
//   std::list stores nodes in heap memory; an iterator to a node remains
//   valid as long as that node is not erased (splice / move operations do
//   NOT invalidate iterators).  Therefore:
//     - get(k)  : map_ lookup → O(1).  Then splice the node to the front
//                 of list_ → O(1) (just pointer re-wiring, no allocation).
//     - put(k,v): If k exists → same as get, then overwrite the value → O(1).
//                 If k is new and cache is full → erase back node + remove
//                 from map_ → O(1) amortised.  Then push_front + insert into
//                 map_ → O(1) amortised.
// =============================================================================

#include "CacheInterface.h"
#include <list>
#include <unordered_map>
#include <utility>   // std::pair

class LRUCache : public CacheInterface {
public:
    explicit LRUCache(int capacity);

    int  get(int key)          override;
    void put(int key, int value) override;
    void reset()               override;

    [[nodiscard]] std::string name() const override { return "LRU"; }

private:
    // -----------------------------------------------------------------------
    // touch(it)
    //   Moves an existing node to the front of list_ (O(1) via splice),
    //   marking it as the most-recently used.
    // -----------------------------------------------------------------------
    void touch(std::list<std::pair<int,int>>::iterator it);

    const int capacity_;

    // Recency-ordered list: front = MRU, back = LRU.
    std::list<std::pair<int,int>> list_;

    // Fast O(1) lookup: key → iterator into list_.
    std::unordered_map<int, std::list<std::pair<int,int>>::iterator> map_;
};
