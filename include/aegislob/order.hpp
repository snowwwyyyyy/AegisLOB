
#pragma once

#include <cstdint>

namespace aegislob {

enum class Side {
    BUY,
    SELL
};

enum class OrderType {
    LIMIT,
    MARKET
};

struct Order {

    std::uint64_t order_id;

    Side side;

    OrderType type;

    std::int64_t price_ticks;

    std::uint32_t quantity;
};

}
