# Cache Eviction Simulator

A modern C++17 benchmark comparing **LRU**, **LFU**, and **FIFO** cache eviction policies under a realistic skewed workload.

---

## Project Structure

```
cache_simulator/
├── caches/
│   ├── CacheInterface.h        # Pure-virtual base class
│   ├── LRUCache.h / .cpp       # O(1) LRU via list + unordered_map of iterators
│   ├── LFUCache.h / .cpp       # O(1) LFU via frequency-bucket lists
│   └── FIFOCache.h / .cpp      # O(1) FIFO via queue + lazy deletion
├── workload/
│   ├── WorkloadGenerator.h
│   └── WorkloadGenerator.cpp   # 80/20 skewed random workload
├── benchmark/
│   ├── BenchmarkEngine.h
│   └── BenchmarkEngine.cpp     # chrono timing, table output, CSV export
├── main.cpp                    # Entry point
├── CMakeLists.txt
├── Makefile
└── README.md
```

---

## Build

### Option A — CMake (recommended)
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
./cache_simulator
```

### Option B — Make
```bash
make
./cache_simulator          # or: make run
```

---

## Output

**Console table** — hits, misses, hit rate %, and OPS for each algorithm × capacity combination.

**results.csv** — machine-readable results written to the working directory.

---

## Algorithm Summary

| Policy | Evicts             | get/put complexity |
|--------|--------------------|--------------------|
| LRU    | Least recently used | O(1) — list splice |
| LFU    | Least frequently used (LRU tie-break) | O(1) — frequency buckets |
| FIFO   | Oldest insertion   | O(1) — queue + lazy deletion |

---

## Workload

- **100,000 operations** per run (30 % PUT, 70 % GET).
- **80/20 hot-key skew**: 20 % of the 1,000-key space receives 80 % of GET traffic.
- Same workload is reused across all capacity levels for a fair comparison.
