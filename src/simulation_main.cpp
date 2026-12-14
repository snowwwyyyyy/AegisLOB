
#include "aegislob/simulation.hpp"
#include "aegislob/event_processor.hpp"

#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>

using namespace aegislob;

int main() {

    SimulationConfig config;

    config.event_count = 100000;
    config.seed = 42;

    MarketSimulator simulator(config);

    std::cout << "Generating market events...\n";

    auto events = simulator.generate_events();

    std::cout << "Generated " << events.size()
              << " events.\n";

    EventProcessor processor;

    auto start = std::chrono::steady_clock::now();

    processor.process_events(events);

    auto end = std::chrono::steady_clock::now();

    double elapsed_ms =
        std::chrono::duration<double, std::milli>(
            end - start
        ).count();

    const auto& trades = processor.get_trade_log();

    std::uint64_t executed_volume = 0;
    std::int64_t traded_notional = 0;

    for (const auto& trade : trades) {
        executed_volume += trade.quantity;

        traded_notional +=
            trade.price_ticks *
            static_cast<std::int64_t>(trade.quantity);
    }

    double throughput =
        static_cast<double>(events.size()) /
        (elapsed_ms / 1000.0);

    std::cout << "\n========== AEGISLOB SIMULATION ==========\n";

    std::cout << "Events processed       : "
              << processor.get_events_processed() << '\n';

    std::cout << "Accepted orders        : "
              << processor.get_accepted_orders() << '\n';

    std::cout << "Rejected orders        : "
              << processor.get_rejected_orders() << '\n';

    std::cout << "Fully filled orders    : "
              << processor.get_fully_filled_orders() << '\n';

    std::cout << "Partially filled orders: "
              << processor.get_partially_filled_orders() << '\n';

    std::cout << "Initially resting orders: "
              << processor.get_resting_orders() << '\n';

    std::cout << "Successful cancellations: "
              << processor.get_successful_cancellations() << '\n';

    std::cout << "Failed cancellations    : "
              << processor.get_failed_cancellations() << '\n';

    std::cout << "----------------------------------------\n";

    std::cout << "Total trades            : "
              << trades.size() << '\n';

    std::cout << "Executed volume         : "
              << executed_volume << '\n';

    std::cout << "Traded notional         : "
              << traded_notional << '\n';

    std::cout << "----------------------------------------\n";

    std::cout << std::fixed << std::setprecision(3);

    std::cout << "Processing time         : "
              << elapsed_ms << " ms\n";

    std::cout << "Throughput              : "
              << throughput << " events/sec\n";

    std::cout << "========================================\n";

    return 0;
}
