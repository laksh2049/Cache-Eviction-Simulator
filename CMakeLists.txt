cmake_minimum_required(VERSION 3.14)
project(CacheEvictionSimulator LANGUAGES CXX)

# Require C++17 for structured bindings (auto& [op, key, val]) and other features.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Aggressive warnings — catch issues early.
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()

# Release build enables -O2 by default; Debug keeps assertions.
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# ── Source files ──────────────────────────────────────────────────────────────
set(SOURCES
    main.cpp
    caches/LRUCache.cpp
    caches/LFUCache.cpp
    caches/FIFOCache.cpp
    workload/WorkloadGenerator.cpp
    benchmark/BenchmarkEngine.cpp
)

add_executable(cache_simulator ${SOURCES})

# Include root so that sub-folder headers can be referenced with their relative
# paths (e.g. #include "caches/LRUCache.h" from benchmark/).
target_include_directories(cache_simulator PRIVATE ${CMAKE_SOURCE_DIR})

# ── Optional: install target ──────────────────────────────────────────────────
install(TARGETS cache_simulator DESTINATION bin)
