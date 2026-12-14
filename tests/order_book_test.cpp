
#include "aegislob/order_book.hpp"
#include "aegislob/order_result.hpp"

#include <gtest/gtest.h>

using namespace aegislob;

// ============================================================
// BASIC ORDER BOOK TESTS
// ============================================================

TEST(OrderBookTest, AddBuyOrder) {
    OrderBook book;

    Order order{1, Side::BUY, OrderType::LIMIT, 500000, 100};

    EXPECT_TRUE(book.add_order(order));
    EXPECT_EQ(book.best_bid(), 500000);
}

TEST(OrderBookTest, AddSellOrder) {
    OrderBook book;

    Order order{2, Side::SELL, OrderType::LIMIT, 500020, 100};

    EXPECT_TRUE(book.add_order(order));
    EXPECT_EQ(book.best_ask(), 500020);
}

TEST(OrderBookTest, RejectDuplicateOrderID) {
    OrderBook book;

    Order order{1, Side::BUY, OrderType::LIMIT, 500000, 100};

    EXPECT_TRUE(book.add_order(order));
    EXPECT_FALSE(book.add_order(order));
}

TEST(OrderBookTest, RejectInvalidQuantity) {
    OrderBook book;

    Order order{1, Side::BUY, OrderType::LIMIT, 500000, 0};

    EXPECT_FALSE(book.add_order(order));
}

TEST(OrderBookTest, CancelExistingOrder) {
    OrderBook book;

    Order order{1, Side::BUY, OrderType::LIMIT, 500000, 100};

    book.add_order(order);

    EXPECT_TRUE(book.cancel_order(1));
    EXPECT_FALSE(book.best_bid().has_value());
}

TEST(OrderBookTest, RejectUnknownCancellation) {
    OrderBook book;

    EXPECT_FALSE(book.cancel_order(999));
}

TEST(OrderBookTest, BestBidAndAsk) {
    OrderBook book;

    book.add_order({1, Side::BUY, OrderType::LIMIT, 500000, 100});
    book.add_order({2, Side::BUY, OrderType::LIMIT, 500100, 50});
    book.add_order({3, Side::SELL, OrderType::LIMIT, 500200, 100});
    book.add_order({4, Side::SELL, OrderType::LIMIT, 500150, 50});

    EXPECT_EQ(book.best_bid(), 500100);
    EXPECT_EQ(book.best_ask(), 500150);
}

// ============================================================
// LIMIT ORDER MATCHING TESTS
// ============================================================

TEST(OrderBookTest, ExecutesFullTrade) {
    OrderBook book;

    book.add_order({1, Side::SELL, OrderType::LIMIT, 500000, 100});

    auto result = book.add_order_and_match(
        {2, Side::BUY, OrderType::LIMIT, 500000, 100}
    );

    EXPECT_EQ(result.status, OrderStatus::FILLED);
    EXPECT_EQ(result.executed_quantity, 100);
    EXPECT_EQ(result.remaining_quantity, 0);

    ASSERT_EQ(result.trades.size(), 1);

    EXPECT_EQ(result.trades[0].buy_order_id, 2);
    EXPECT_EQ(result.trades[0].sell_order_id, 1);
    EXPECT_EQ(result.trades[0].price_ticks, 500000);
    EXPECT_EQ(result.trades[0].quantity, 100);

    EXPECT_FALSE(book.best_ask().has_value());
    EXPECT_FALSE(book.best_bid().has_value());
}

TEST(OrderBookTest, ExecutesPartialTrade) {
    OrderBook book;

    book.add_order({1, Side::SELL, OrderType::LIMIT, 500000, 100});

    auto result = book.add_order_and_match(
        {2, Side::BUY, OrderType::LIMIT, 500000, 40}
    );

    EXPECT_EQ(result.status, OrderStatus::FILLED);
    EXPECT_EQ(result.executed_quantity, 40);
    EXPECT_EQ(result.remaining_quantity, 0);

    ASSERT_EQ(result.trades.size(), 1);

    EXPECT_EQ(result.trades[0].quantity, 40);
    EXPECT_EQ(book.best_ask(), 500000);
}

TEST(OrderBookTest, MatchesMultiplePriceLevels) {
    OrderBook book;

    book.add_order({1, Side::SELL, OrderType::LIMIT, 500000, 40});
    book.add_order({2, Side::SELL, OrderType::LIMIT, 500010, 30});
    book.add_order({3, Side::SELL, OrderType::LIMIT, 500020, 50});

    auto result = book.add_order_and_match(
        {4, Side::BUY, OrderType::LIMIT, 500020, 100}
    );

    EXPECT_EQ(result.status, OrderStatus::FILLED);

    ASSERT_EQ(result.trades.size(), 3);

    EXPECT_EQ(result.trades[0].quantity, 40);
    EXPECT_EQ(result.trades[1].quantity, 30);
    EXPECT_EQ(result.trades[2].quantity, 30);

    EXPECT_EQ(result.trades[0].price_ticks, 500000);
    EXPECT_EQ(result.trades[1].price_ticks, 500010);
    EXPECT_EQ(result.trades[2].price_ticks, 500020);

    EXPECT_EQ(book.best_ask(), 500020);
}

TEST(OrderBookTest, MaintainsFIFOAtSamePrice) {
    OrderBook book;

    book.add_order({1, Side::SELL, OrderType::LIMIT, 500000, 50});
    book.add_order({2, Side::SELL, OrderType::LIMIT, 500000, 50});

    auto result = book.add_order_and_match(
        {3, Side::BUY, OrderType::LIMIT, 500000, 70}
    );

    EXPECT_EQ(result.status, OrderStatus::FILLED);

    ASSERT_EQ(result.trades.size(), 2);

    EXPECT_EQ(result.trades[0].sell_order_id, 1);
    EXPECT_EQ(result.trades[1].sell_order_id, 2);

    EXPECT_EQ(result.trades[0].quantity, 50);
    EXPECT_EQ(result.trades[1].quantity, 20);
}

// ============================================================
// MARKET ORDER TESTS
// ============================================================

TEST(OrderBookTest, MarketBuyConsumesBestAsks) {
    OrderBook book;

    book.add_order({1, Side::SELL, OrderType::LIMIT, 500000, 40});
    book.add_order({2, Side::SELL, OrderType::LIMIT, 500010, 30});
    book.add_order({3, Side::SELL, OrderType::LIMIT, 500020, 50});

    auto result = book.add_order_and_match(
        {4, Side::BUY, OrderType::MARKET, 0, 100}
    );

    EXPECT_EQ(result.status, OrderStatus::FILLED);
    EXPECT_EQ(result.executed_quantity, 100);
    EXPECT_EQ(result.remaining_quantity, 0);

    ASSERT_EQ(result.trades.size(), 3);

    EXPECT_EQ(result.trades[0].quantity, 40);
    EXPECT_EQ(result.trades[1].quantity, 30);
    EXPECT_EQ(result.trades[2].quantity, 30);

    EXPECT_EQ(result.trades[0].price_ticks, 500000);
    EXPECT_EQ(result.trades[1].price_ticks, 500010);
    EXPECT_EQ(result.trades[2].price_ticks, 500020);

    EXPECT_EQ(book.best_ask(), 500020);
}

TEST(OrderBookTest, MarketOrderDoesNotRestInBook) {
    OrderBook book;

    auto result = book.add_order_and_match(
        {1, Side::BUY, OrderType::MARKET, 0, 100}
    );

    EXPECT_EQ(result.status, OrderStatus::REJECTED);
    EXPECT_EQ(result.executed_quantity, 0);
    EXPECT_EQ(result.remaining_quantity, 100);
    EXPECT_TRUE(result.trades.empty());

    EXPECT_FALSE(book.best_bid().has_value());
}

TEST(OrderBookTest, MarketOrderDiscardsUnfilledQuantity) {
    OrderBook book;

    book.add_order({1, Side::SELL, OrderType::LIMIT, 500000, 40});

    auto result = book.add_order_and_match(
        {2, Side::BUY, OrderType::MARKET, 0, 100}
    );

    EXPECT_EQ(
        result.status,
        OrderStatus::PARTIALLY_FILLED_CANCELLED
    );

    EXPECT_EQ(result.executed_quantity, 40);
    EXPECT_EQ(result.remaining_quantity, 60);

    ASSERT_EQ(result.trades.size(), 1);
    EXPECT_EQ(result.trades[0].quantity, 40);

    EXPECT_FALSE(book.best_bid().has_value());
    EXPECT_FALSE(book.best_ask().has_value());
}

// ============================================================
// ORDER RESULT TESTS
// ============================================================

TEST(OrderBookTest, UnmatchedLimitOrderRestsInBook) {
    OrderBook book;

    auto result = book.add_order_and_match(
        {1, Side::BUY, OrderType::LIMIT, 500000, 100}
    );

    EXPECT_EQ(result.status, OrderStatus::RESTING);
    EXPECT_EQ(result.executed_quantity, 0);
    EXPECT_EQ(result.remaining_quantity, 100);
    EXPECT_TRUE(result.trades.empty());

    EXPECT_EQ(book.best_bid(), 500000);
}

TEST(OrderBookTest, PartiallyFilledLimitOrderRestsRemainder) {
    OrderBook book;

    book.add_order({1, Side::SELL, OrderType::LIMIT, 500000, 40});

    auto result = book.add_order_and_match(
        {2, Side::BUY, OrderType::LIMIT, 500000, 100}
    );

    EXPECT_EQ(result.status, OrderStatus::PARTIALLY_FILLED);
    EXPECT_EQ(result.executed_quantity, 40);
    EXPECT_EQ(result.remaining_quantity, 60);

    ASSERT_EQ(result.trades.size(), 1);

    EXPECT_EQ(book.best_bid(), 500000);
}
