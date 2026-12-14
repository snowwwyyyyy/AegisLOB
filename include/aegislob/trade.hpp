#pragma once

#include <cstdint>

namespace aegislob{

    struct Trade {
        std::uint64_t buy_order_id;
        std::uint64_t sell_order_id;

        std::uint64_t price_ticks;
        std::uint64_t quantity;
    };

}