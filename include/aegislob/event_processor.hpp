
#pragma once
#include "aegislob/order_result.hpp"
#include "aegislob/market_event.hpp"
#include "aegislob/order_book.hpp"

#include <cstdint>
#include <vector>

namespace aegislob {

class EventProcessor {

private:

    OrderBook book;

    std::vector<Trade> trade_log;
    std::uint64_t accepted_orders = 0;
    std::uint64_t rejected_orders = 0;
    std::uint64_t fully_filled_orders = 0;
    std::uint64_t partially_filled_orders = 0;
    std::uint64_t resting_orders = 0;
    std::uint64_t events_processed = 0;
    std::uint64_t successful_cancellations = 0;
    std::uint64_t failed_cancellations = 0;

public:

    void process_event(const MarketEvent& event);

    void process_events(
        const std::vector<MarketEvent>& events
    );

    void print_state() const;

    std::uint64_t get_accepted_orders() const;
    std::uint64_t get_rejected_orders() const;
    std::uint64_t get_fully_filled_orders() const;
    std::uint64_t get_partially_filled_orders() const;
    std::uint64_t get_resting_orders() const;

    const OrderBook& get_order_book() const;

    const std::vector<Trade>& get_trade_log() const;

    std::uint64_t get_events_processed() const;

    std::uint64_t get_successful_cancellations() const;

    std::uint64_t get_failed_cancellations() const;
};

}
