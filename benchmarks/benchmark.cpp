
#include "aegislob/event_processor.hpp"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace aegislob;

int main() {
    constexpr std::uint64_t NUM_EVENTS = 100000;
    constexpr int ITERATIONS = 11;

    std::vector<MarketEvent> events;
    events.reserve(NUM_EVENTS);

    std::uint64_t next_id = 1;
    std::uint64_t timestamp = 1;

    // Phase 1: Build resting liquidity on both sides.
    for (int i = 0; i < 20000; ++i) {
        std::int64_t price = 500000 + (i % 20) * 10;

        events.push_back({
            timestamp++,
            EventType::NEW_ORDER,
            {next_id++, Side::SELL, OrderType::LIMIT,
             price + 100, 100},
            0
        });

        events.push_back({
            timestamp++,
            EventType::NEW_ORDER,
            {next_id++, Side::BUY, OrderType::LIMIT,
             price - 100, 100},
            0
        });
    }
    for (std::uint64_t id = 1; id <= 40000; id += 4) {
        events.push_back({
            timestamp++,
            EventType::CANCEL_ORDER,
            {},
            id
        });
    }
    // Phase 2: Aggressive orders interact with resting liquidity.
    for (int i = 0; i < 30000; ++i) {
        std::int64_t price = 500000 + (i % 20) * 10;

        Side side = (i % 2 == 0) ? Side::BUY : Side::SELL;

        events.push_back({
            timestamp++,
            EventType::NEW_ORDER,
            {next_id++, side, OrderType::LIMIT,
             price + ((side == Side::BUY) ? 200 : -200),
             150},
            0
        });
    }

    // Phase 3: Add market orders.
    for (int i = 0; i < 10000; ++i) {
        Side side = (i % 2 == 0) ? Side::BUY : Side::SELL;

        events.push_back({
            timestamp++,
            EventType::NEW_ORDER,
            {next_id++, side, OrderType::MARKET, 0, 50},
            0
        });
    }

    // Phase 4: Cancel some known resting orders.
    

    std::vector<double> timings;
    std::uint64_t verified_trades = 0;
    std::uint64_t successful_cancellations = 0;
    std::uint64_t failed_cancellations = 0;

    // Warm-up.
    {
        EventProcessor processor;
        processor.process_events(events);
    }

    // Measured runs.
    for (int i = 0; i < ITERATIONS; ++i) {
        EventProcessor processor;

        auto start = std::chrono::steady_clock::now();
        processor.process_events(events);
        auto end = std::chrono::steady_clock::now();

        double elapsed =
            std::chrono::duration<double>(end - start).count();

        timings.push_back(elapsed);
        verified_trades = processor.get_trade_log().size();
        successful_cancellations =
        processor.get_successful_cancellations();

        failed_cancellations =
        processor.get_failed_cancellations();
    }

    std::sort(timings.begin(), timings.end());

    double median = timings[ITERATIONS / 2];
    double total = 0;

    for (double t : timings) {
        total += t;
    }

    double average = total / ITERATIONS;

    std::cout << "\n========== AEGISLOB MIXED BENCHMARK ==========\n";
    std::cout << "Events processed : " << events.size() << '\n';
    std::cout << "Trades generated : " << verified_trades << '\n';
    std::cout << "Iterations       : " << ITERATIONS << '\n';

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Minimum time     : " << timings.front() * 1000 << " ms\n";
    std::cout << "Median time      : " << median * 1000 << " ms\n";
    std::cout << "Average time     : " << average * 1000 << " ms\n";
    std::cout << "Maximum time     : " << timings.back() * 1000 << " ms\n";

    std::cout << std::setprecision(2);
    std::cout << "Median events/sec: "
              << events.size() / median << '\n';

    std::cout << "Successful cancels: "
          << successful_cancellations << '\n';

    std::cout << "Failed cancels    : "
          << failed_cancellations << '\n';

    std::cout << "===============================================\n";

    return 0;
}
