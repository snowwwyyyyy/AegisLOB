
#include "aegislob/event_processor.hpp"

#include <iostream>

namespace aegislob {

void EventProcessor::process_event(const MarketEvent& event) {

    ++events_processed;

    switch (event.event_type) {

        case EventType::NEW_ORDER: {

            OrderResult result = book.add_order_and_match(event.order);

            for (const auto& trade : result.trades) {
                trade_log.push_back(trade);
            }

            switch (result.status) {

                case OrderStatus::REJECTED:
                    ++rejected_orders;
                    break;

                case OrderStatus::RESTING:
                    ++accepted_orders;
                    ++resting_orders;
                    break;

                case OrderStatus::PARTIALLY_FILLED:
                    ++accepted_orders;
                    ++partially_filled_orders;
                    break;

                case OrderStatus::FILLED:
                    ++accepted_orders;
                    ++fully_filled_orders;
                    break;

                case OrderStatus::PARTIALLY_FILLED_CANCELLED:
                    ++accepted_orders;
                    ++partially_filled_orders;
                    break;
            }

            break;
        }

        case EventType::CANCEL_ORDER: {

            if (book.cancel_order(event.cancel_order_id)) {
                ++successful_cancellations;
            } else {
                ++failed_cancellations;
            }

            break;
        }
    }
}

void EventProcessor::process_events(
    const std::vector<MarketEvent>& events
) {
    for (const auto& event : events) {
        process_event(event);
    }
}

void EventProcessor::print_state() const {

    book.print_book();

    std::cout << "\nTRADE LOG:\n";

    for (const auto& trade : trade_log) {

        std::cout << "BUY ID: " << trade.buy_order_id
                  << " | SELL ID: " << trade.sell_order_id
                  << " | PRICE: " << trade.price_ticks
                  << " | QTY: " << trade.quantity << '\n';
    }

    std::cout << "\nTotal trades: " << trade_log.size();

    std::cout << "\n\n========== EVENT STATISTICS ==========\n";

    std::cout << "Events processed       : " << events_processed << '\n';
    std::cout << "Accepted orders        : " << accepted_orders << '\n';
    std::cout << "Rejected orders        : " << rejected_orders << '\n';
    std::cout << "Fully filled orders    : " << fully_filled_orders << '\n';
    std::cout << "Partially filled orders: " << partially_filled_orders << '\n';
    std::cout << "Resting orders         : " << resting_orders << '\n';

    std::cout << "Successful cancellations: "
              << successful_cancellations << '\n';

    std::cout << "Failed cancellations    : "
              << failed_cancellations << '\n';

    std::cout << "======================================\n";
}

const OrderBook& EventProcessor::get_order_book() const {
    return book;
}

const std::vector<Trade>& EventProcessor::get_trade_log() const {
    return trade_log;
}

std::uint64_t EventProcessor::get_events_processed() const {
    return events_processed;
}

std::uint64_t EventProcessor::get_successful_cancellations() const {
    return successful_cancellations;
}

std::uint64_t EventProcessor::get_failed_cancellations() const {
    return failed_cancellations;
}

std::uint64_t EventProcessor::get_accepted_orders() const {
    return accepted_orders;
}

std::uint64_t EventProcessor::get_rejected_orders() const {
    return rejected_orders;
}

std::uint64_t EventProcessor::get_fully_filled_orders() const {
    return fully_filled_orders;
}

std::uint64_t EventProcessor::get_partially_filled_orders() const {
    return partially_filled_orders;
}

std::uint64_t EventProcessor::get_resting_orders() const {
    return resting_orders;
}

}
