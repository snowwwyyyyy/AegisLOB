
#include "aegislob/event_processor.hpp"

#include <iostream>
#include <vector>

using namespace aegislob;

int main() {

    EventProcessor processor;

    std::vector<MarketEvent> events = {

        // Initial sell liquidity
        {1000, EventType::NEW_ORDER,
         {101, Side::SELL, OrderType::LIMIT, 500020, 100}, 0},

        {1001, EventType::NEW_ORDER,
         {102, Side::SELL, OrderType::LIMIT, 500030, 200}, 0},

        // Initial buy liquidity
        {1002, EventType::NEW_ORDER,
         {103, Side::BUY, OrderType::LIMIT, 500000, 150}, 0},

        {1003, EventType::NEW_ORDER,
         {104, Side::BUY, OrderType::LIMIT, 499990, 100}, 0},

        // Incoming aggressive buy: should execute against ask 500020
        {1004, EventType::NEW_ORDER,
         {105, Side::BUY, OrderType::LIMIT, 500020, 60}, 0},

        // Cancel remaining quantity of order 101
        {1005, EventType::CANCEL_ORDER, {}, 101},

        // Incoming aggressive sell
        {1006, EventType::NEW_ORDER,
         {106, Side::SELL, OrderType::LIMIT, 500000, 100}, 0}
    };

    processor.process_events(events);

    processor.print_state();

    std::cout << "\nTotal trades: "
              << processor.get_trade_log().size()
              << '\n';

    return 0;
}
