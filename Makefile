# =============================================================================
# Makefile  —  Cache Eviction Simulator
# Usage:
#   make            → build release binary  (./cache_simulator)
#   make debug      → build with -g -O0
#   make run        → build and run
#   make clean      → remove build artefacts
# =============================================================================

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Wshadow -O2
DBG_FLAGS := -std=c++17 -Wall -Wextra -g -O0 -DDEBUG

TARGET := cache_simulator

SRCS := main.cpp \
        caches/LRUCache.cpp \
        caches/LFUCache.cpp \
        caches/FIFOCache.cpp \
        workload/WorkloadGenerator.cpp \
        benchmark/BenchmarkEngine.cpp

OBJS := $(SRCS:.cpp=.o)

.PHONY: all debug run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -I. -c -o $@ $<

debug: CXXFLAGS := $(DBG_FLAGS)
debug: $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET) results.csv
