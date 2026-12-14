
#include "aegislob/order_book.hpp"
#include <algorithm>
#include <vector>
#include <iostream>
#include <iterator>

namespace aegislob {

    bool OrderBook::add_order(const Order& order) {

        if (order.order_id == 0 ||
            order.price_ticks <= 0 ||
            order.quantity == 0 ||
            order.type != OrderType::LIMIT) {
            return false;
        }

        if (order_index.find(order.order_id) != order_index.end()) {
            return false;
        }

        if (order.side == Side::BUY) {

            auto& level = bids[order.price_ticks];

            level.orders.push_back(order);

            auto order_iterator = std::prev(level.orders.end());

            level.total_quantity += order.quantity;

            order_index.emplace(
                order.order_id,
                OrderLocation{
                    Side::BUY,
                    order.price_ticks,
                    order_iterator
                }
            );

        } else {

            auto& level = asks[order.price_ticks];

            level.orders.push_back(order);

            auto order_iterator = std::prev(level.orders.end());

            level.total_quantity += order.quantity;

            order_index.emplace(
                order.order_id,
                OrderLocation{
                    Side::SELL,
                    order.price_ticks,
                    order_iterator
                }
            );
        }

        return true;
    }


    bool OrderBook::cancel_order(std::uint64_t order_id) {

        auto it = order_index.find(order_id);

        if (it == order_index.end()) {
            return false;
        }

        const OrderLocation& location = it->second;

        if (location.side == Side::BUY) {

            auto level_it = bids.find(location.price);
            auto& level = level_it->second;

            level.total_quantity -= location.order_iterator->quantity;

            level.orders.erase(location.order_iterator);

            if (level.orders.empty()) {
                bids.erase(level_it);
            }

        } else {

            auto level_it = asks.find(location.price);
            auto& level = level_it->second;

            level.total_quantity -= location.order_iterator->quantity;

            level.orders.erase(location.order_iterator);

            if (level.orders.empty()) {
                asks.erase(level_it);
            }
        }

        order_index.erase(it);

        return true;
    }


    std::optional<std::int64_t> OrderBook::best_bid() const {

        if (bids.empty()) {
            return std::nullopt;
        }

        return bids.begin()->first;
    }


    std::optional<std::int64_t> OrderBook::best_ask() const {

        if (asks.empty()) {
            return std::nullopt;
        }

        return asks.begin()->first;
    }


    void OrderBook::print_book() const {

        std::cout << "\n========== AEGISLOB ==========\n";

        std::cout << "\nASKS:\n";

        for (const auto& [price, level] : asks) {

            std::cout << price
                    << " | "
                    << level.total_quantity
                    << '\n';
        }

        std::cout << "\nBIDS:\n";

        for (const auto& [price, level] : bids) {

            std::cout << price
                    << " | "
                    << level.total_quantity
                    << '\n';
        }

        std::cout << "==============================\n";
    }

    


OrderResult OrderBook::add_order_and_match(const Order& order) {

    OrderResult result{
        OrderStatus::REJECTED,
        order.order_id,
        order.quantity,
        0,
        order.quantity,
        {}
    };

    if (order.order_id == 0 ||
        order.quantity == 0 ||
        (order.type != OrderType::LIMIT &&
         order.type != OrderType::MARKET) ||
        (order.type == OrderType::LIMIT && order.price_ticks <= 0) ||
        (order.side != Side::BUY && order.side != Side::SELL) ||
        order_index.find(order.order_id) != order_index.end()) {

        return result;
    }

    Order incoming = order;

    if (incoming.side == Side::BUY) {

        while (incoming.quantity > 0 && !asks.empty()) {

            auto best_ask_it = asks.begin();

            if (incoming.type == OrderType::LIMIT &&
                best_ask_it->first > incoming.price_ticks) {
                break;
            }

            auto& level = best_ask_it->second;
            auto& resting_order = level.orders.front();

            std::uint32_t executed_quantity =
                std::min(incoming.quantity, resting_order.quantity);

            result.trades.push_back({
                incoming.order_id,
                resting_order.order_id,
                best_ask_it->first,
                executed_quantity
            });

            incoming.quantity -= executed_quantity;
            resting_order.quantity -= executed_quantity;
            level.total_quantity -= executed_quantity;

            if (resting_order.quantity == 0) {
                order_index.erase(resting_order.order_id);
                level.orders.pop_front();
            }

            if (level.orders.empty()) {
                asks.erase(best_ask_it);
            }
        }

    } else {

        while (incoming.quantity > 0 && !bids.empty()) {

            auto best_bid_it = bids.begin();

            if (incoming.type == OrderType::LIMIT &&
                best_bid_it->first < incoming.price_ticks) {
                break;
            }

            auto& level = best_bid_it->second;
            auto& resting_order = level.orders.front();

            std::uint32_t executed_quantity =
                std::min(incoming.quantity, resting_order.quantity);

            result.trades.push_back({
                resting_order.order_id,
                incoming.order_id,
                best_bid_it->first,
                executed_quantity
            });

            incoming.quantity -= executed_quantity;
            resting_order.quantity -= executed_quantity;
            level.total_quantity -= executed_quantity;

            if (resting_order.quantity == 0) {
                order_index.erase(resting_order.order_id);
                level.orders.pop_front();
            }

            if (level.orders.empty()) {
                bids.erase(best_bid_it);
            }
        }
    }

    result.executed_quantity =
        order.quantity - incoming.quantity;

    result.remaining_quantity = incoming.quantity;

    if (incoming.quantity == 0) {

        result.status = OrderStatus::FILLED;

    } else if (incoming.type == OrderType::MARKET) {

        result.status = result.executed_quantity > 0
            ? OrderStatus::PARTIALLY_FILLED_CANCELLED
            : OrderStatus::REJECTED;

    } else {

        bool accepted = add_order(incoming);

        if (!accepted) {
            result.status = OrderStatus::REJECTED;
            return result;
        }

        result.status = result.executed_quantity > 0
            ? OrderStatus::PARTIALLY_FILLED
            : OrderStatus::RESTING;
    }

    return result;
}

    // Add unfilled quantity to the book
}



