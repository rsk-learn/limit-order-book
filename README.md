# Limit Order Book Matching Engine

A FIFO price–time priority limit order book implemented in C++.

## Features
- Limit and market orders
- Partial fills and order cancellation
- Unit testing with Catch2
- CMake-based build system

## Build & Run
```bash
cmake -S . -B build
cmake --build build
./build/lob_main
./build/lob_tests
