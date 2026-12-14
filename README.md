# AegisLOB

### A C++20 Limit Order Book and Event-Driven Matching Engine

AegisLOB is a high-performance, event-driven limit order book simulator written in modern C++. It models core exchange mechanics, including price-time priority, order matching, partial executions, cancellations, and market-event processing.

The project explores the data structures, algorithms, and performance considerations behind electronic trading systems.

## Features

- **Limit and Market Orders:** Supports incoming buy and sell orders.
- **Price-Time Priority:** Matches orders at the best available price, preserving FIFO execution within each price level.
- **Partial Executions:** Handles partially filled orders and updates remaining quantities.
- **Order Cancellation:** Supports efficient cancellation through an order ID index.
- **Event Processing:** Processes streams of new-order and cancellation events.
- **Trade Logging:** Records execution prices, quantities, and participating order IDs.
- **Market Simulation:** Generates configurable synthetic market-event streams.
- **Benchmarking:** Measures event-processing throughput and execution time.
- **Automated Testing:** Includes GoogleTest-based order-book tests.

## Architecture

```text
                Market Events
                      |
                      v
              Event Processor
                      |
                      v
              Matching Engine
                      |
             +--------+--------+
             |                 |
             v                 v
          Bid Book          Ask Book
             |                 |
             +--------+--------+
                      |
                      v
                Trade Execution
                      |
                      v
                  Trade Log
```

### Core Data Structures

| Component | Implementation |
|---|---|
| Bid price levels | `std::map` with descending order |
| Ask price levels | `std::map` with ascending order |
| Orders at each price | `std::list` |
| Order ID lookup | `std::unordered_map` |
| Trade history | `std::vector` |

Prices are represented using integer ticks rather than floating-point values to avoid precision errors.

## Technology Stack

- C++20
- STL
- CMake
- GCC
- GoogleTest
- Linux / Ubuntu

## Project Structure

```text
aegislob/
├── include/
│   └── aegislob/
│       ├── order.hpp
│       ├── trade.hpp
│       ├── order_book.hpp
│       ├── order_result.hpp
│       ├── market_event.hpp
│       ├── event_processor.hpp
│       └── simulation.hpp
├── src/
│   ├── main.cpp
│   ├── order_book.cpp
│   ├── event_processor.cpp
│   ├── simulation.cpp
│   └── simulation_main.cpp
├── tests/
│   └── order_book_test.cpp
├── benchmarks/
│   └── benchmark.cpp
├── CMakeLists.txt
└── README.md
```

## Build Instructions

### Requirements

- C++20-compatible compiler
- CMake 3.20+
- GoogleTest

### Build

```bash
git clone https://github.com/YOUR_USERNAME/aegislob.git
cd aegislob

cmake -S . -B build
cmake --build build -j
```

### Run the matching-engine demo

```bash
./build/aegislob
```

### Run tests

```bash
./build/order_book_tests
```

### Run the market simulation

```bash
./build/aegislob_simulation
```

### Run the benchmark

```bash
./build/aegislob_benchmark
```

## Performance

A mixed workload benchmark was executed with 90,000 events.

| Metric | Result |
|---|---:|
| Events processed | 90,000 |
| Trades generated | 40,000 |
| Iterations | 11 |
| Median processing time | 5.707 ms |
| Median throughput | 15.77 million events/sec |
| Successful cancellations | 10,000 |

The benchmark measures the event-processing and matching pipeline on the development machine. Results are machine-dependent and should not be interpreted as production exchange performance.

## Testing

The order-book test suite currently contains 16 passing GoogleTest cases covering:

- Order insertion and validation
- Duplicate order rejection
- Order cancellation
- Best bid and ask retrieval
- Full and partial executions
- Multiple price-level matching
- FIFO execution priority
- Market-order matching
- Unmatched limit orders
- Partially filled resting orders

## Roadmap

- [x] Core limit order book
- [x] Price-time priority matching
- [x] Market and limit order handling
- [x] Partial execution support
- [x] Order cancellation
- [x] Event-processing pipeline
- [x] Trade logging and statistics
- [x] Synthetic market-event simulation




- [x] Initial performance benchmarking
- [ ] Binary market-data feed parser
- [ ] Historical market-data replay
- [ ] Latency distribution analysis (p50/p95/p99)
- [ ] Profiling and performance optimization
- [ ] Python-based market microstructure visualization

## Disclaimer

AegisLOB is an educational and engineering project designed to explore exchange-style matching mechanics and low-latency system design. It is not a production trading engine.

## Author

Developed as a C++ systems engineering project focused on quantitative trading infrastructure, market microstructure, and performance-oriented software design.
