
#pragma once

#include "aegislob/market_event.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace aegislob {

struct SimulationConfig {
    std::size_t event_count = 100000;
    std::uint64_t seed = 42;

    double limit_order_probability = 0.60;
    double market_order_probability = 0.25;
    double cancel_probability = 0.15;

    std::int64_t reference_price = 500000;
    std::int64_t price_range = 100;
};

class MarketSimulator {
public:
    explicit MarketSimulator(const SimulationConfig& config);

    std::vector<MarketEvent> generate_events();

private:
    SimulationConfig config;
};

}
