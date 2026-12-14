
#include "aegislob/simulation.hpp"
#include "aegislob/order_book.hpp"

#include <cmath>
#include <random>
#include <stdexcept>
#include <vector>

namespace aegislob {

MarketSimulator::MarketSimulator(const SimulationConfig& config)
    : config(config) {

    if (
        config.event_count == 0 ||
        config.reference_price <= config.price_range ||
        config.price_range < 0 ||
        config.limit_order_probability < 0.0 ||
        config.market_order_probability < 0.0 ||
        config.cancel_probability < 0.0 ||
        config.limit_order_probability > 1.0 ||
        config.market_order_probability > 1.0 ||
        config.cancel_probability > 1.0 ||
        std::abs(
            config.limit_order_probability +
            config.market_order_probability +
            config.cancel_probability - 1.0
        ) > 1e-9 ||
        config.limit_order_probability +
        config.market_order_probability == 0.0
    ) {
        throw std::invalid_argument(
            "Invalid simulation configuration"
        );
    }
}

std::vector<MarketEvent> MarketSimulator::generate_events() {

    std::mt19937_64 rng(config.seed);

    std::uniform_real_distribution<double> event_dist(0.0, 1.0);
    std::uniform_int_distribution<int> side_dist(0, 1);
    std::uniform_int_distribution<int> quantity_dist(1, 100);

    std::uniform_int_distribution<std::int64_t> price_dist(
        -config.price_range,
        config.price_range
    );

    std::vector<MarketEvent> events;
    events.reserve(config.event_count);

    // Shadow book tracks the same market activity
    // as the final event processor.
    OrderBook shadow_book;

    // Candidate IDs are orders that may still be resting.
    std::vector<std::uint64_t> cancellation_candidates;

    std::uint64_t next_order_id = 1;

    const double limit_ratio =
        config.limit_order_probability /
        (config.limit_order_probability +
         config.market_order_probability);

    for (std::size_t i = 0; i < config.event_count; ++i) {

        double event_choice = event_dist(rng);

        // Attempt a cancellation.
        if (
            event_choice < config.cancel_probability &&
            !cancellation_candidates.empty()
        ) {

            bool cancellation_created = false;

            // Remove stale candidates until we find
            // an order that is actually resting.
            while (!cancellation_candidates.empty()) {

                std::uniform_int_distribution<std::size_t>
                    cancel_dist(
                        0,
                        cancellation_candidates.size() - 1
                    );

                std::size_t index = cancel_dist(rng);

                std::uint64_t cancel_id =
                    cancellation_candidates[index];

                cancellation_candidates[index] =
                    cancellation_candidates.back();

                cancellation_candidates.pop_back();

                if (shadow_book.cancel_order(cancel_id)) {

                    events.push_back({
                        static_cast<std::uint64_t>(i + 1),
                        EventType::CANCEL_ORDER,
                        {},
                        cancel_id
                    });

                    cancellation_created = true;
                    break;
                }
            }

            if (cancellation_created) {
                continue;
            }
        }

        // Generate a new order.
        Side side = side_dist(rng) == 0
            ? Side::BUY
            : Side::SELL;

        OrderType type =
            event_dist(rng) < limit_ratio
                ? OrderType::LIMIT
                : OrderType::MARKET;

        std::int64_t price =
            config.reference_price + price_dist(rng);

        std::uint32_t quantity =
            static_cast<std::uint32_t>(quantity_dist(rng));

        std::uint64_t order_id = next_order_id++;

        Order order{
            order_id,
            side,
            type,
            type == OrderType::LIMIT ? price : 0,
            quantity
        };

        // Process the order in the shadow book.
        OrderResult result =
            shadow_book.add_order_and_match(order);

        // Only orders with a resting remainder
        // become cancellation candidates.
        if (
            result.status == OrderStatus::RESTING ||
            result.status == OrderStatus::PARTIALLY_FILLED
        ) {
            cancellation_candidates.push_back(order_id);
        }

        events.push_back({
            static_cast<std::uint64_t>(i + 1),
            EventType::NEW_ORDER,
            order,
            0
        });
    }

    return events;
}

}
