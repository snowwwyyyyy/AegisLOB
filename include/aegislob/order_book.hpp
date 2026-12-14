
#pragma once

#include "aegislob/order.hpp"
#include <vector>
#include "aegislob/trade.hpp"
#include "aegislob/order_result.hpp"
#include <cstdint>
#include <functional>
#include <list>
#include <map>
#include <optional>
#include <unordered_map>

namespace aegislob {

class OrderBook {

private:

    using OrderList = std::list<Order>;

    struct PriceLevel {
        OrderList orders;
        std::uint64_t total_quantity = 0;
    };

    using BidMap = std::map<
        std::int64_t,
        PriceLevel,
        std::greater<>
    >;

    using AskMap = std::map<
        std::int64_t,
        PriceLevel,
        std::less<>
    >;

    struct OrderLocation {
        Side side;
        std::int64_t price;
        OrderList::iterator order_iterator;
    };

    BidMap bids;
    AskMap asks;

    std::unordered_map<
        std::uint64_t,
        OrderLocation
    > order_index;

public:

    OrderResult add_order_and_match(const Order& order);
    
    bool add_order(const Order& order);

    bool cancel_order(std::uint64_t order_id);

    std::optional<std::int64_t> best_bid() const;

    std::optional<std::int64_t> best_ask() const;

    void print_book() const;

};

}
