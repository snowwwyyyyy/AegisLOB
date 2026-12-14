
#pragma once

#include "aegislob/order.hpp"

#include <cstdint>

namespace aegislob {

enum class EventType {
    NEW_ORDER,
    CANCEL_ORDER
};

struct MarketEvent {
    std::uint64_t timestamp;
    EventType event_type;
    Order order;
    std::uint64_t cancel_order_id;
};

}
