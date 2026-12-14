
#pragma once

#include "aegislob/trade.hpp"

#include <cstdint>
#include <vector>

namespace aegislob {

enum class OrderStatus {
    REJECTED,
    RESTING,
    PARTIALLY_FILLED,
    FILLED,
    PARTIALLY_FILLED_CANCELLED
};

struct OrderResult {

    OrderStatus status;

    std::uint64_t order_id;

    std::uint32_t original_quantity;

    std::uint32_t executed_quantity;

    std::uint32_t remaining_quantity;

    std::vector<Trade> trades;
};

}
