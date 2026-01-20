#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "../src/Book.h"
#include "../src/Order.h"

TEST_CASE("Full limit order match") {
    Book book;

    book.placeOrder(std::make_unique<Order>(
        1, Side::Sell, Type::Limit, 100.0, 10, "Alice"));

    book.placeOrder(std::make_unique<Order>(
        2, Side::Buy, Type::Limit, 100.0, 10, "Bob"));

    REQUIRE(book.getVolumeAtPrice(100.0, Side::Buy) == 0);
    REQUIRE(book.getVolumeAtPrice(100.0, Side::Sell) == 0);
}

TEST_CASE("FIFO matching at same price") {
    Book book;

    book.placeOrder(std::make_unique<Order>(
        1, Side::Sell, Type::Limit, 100.0, 5, "A"));

    book.placeOrder(std::make_unique<Order>(
        2, Side::Sell, Type::Limit, 100.0, 5, "B"));

    book.placeOrder(std::make_unique<Order>(
        3, Side::Buy, Type::Limit, 100.0, 5, "C"));

    REQUIRE(book.getVolumeAtPrice(100.0, Side::Sell) == 5);
}

TEST_CASE("Partial fill leaves remaining volume") {
    Book book;

    book.placeOrder(std::make_unique<Order>(1, Side::Sell, Type::Limit, 101.0, 10, "S"));
    book.placeOrder(std::make_unique<Order>(2, Side::Buy,  Type::Limit, 101.0, 4,  "B"));

    REQUIRE(book.getVolumeAtPrice(101.0, Side::Sell) == 6);
}

TEST_CASE("Market order never rests") {
    Book book;

    book.placeOrder(std::make_unique<Order>(1, Side::Buy, Type::Market, 0.0, 10, "M"));

    REQUIRE(book.getVolumeAtPrice(0.0, Side::Buy) == 0);
}

TEST_CASE("Buy limit respects price constraint") {
    Book book;

    book.placeOrder(std::make_unique<Order>(1, Side::Sell, Type::Limit, 105.0, 5, "S"));
    book.placeOrder(std::make_unique<Order>(2, Side::Buy,  Type::Limit, 100.0, 5, "B"));

    REQUIRE(book.getVolumeAtPrice(105.0, Side::Sell) == 5);
}

TEST_CASE("Best price matched before FIFO") {
    Book book;

    book.placeOrder(std::make_unique<Order>(1, Side::Sell, Type::Limit, 101.0, 5, "S1"));
    book.placeOrder(std::make_unique<Order>(2, Side::Sell, Type::Limit, 100.0, 5, "S2"));
    book.placeOrder(std::make_unique<Order>(3, Side::Buy,  Type::Limit, 101.0, 5, "B"));

    REQUIRE(book.getVolumeAtPrice(101.0, Side::Sell) == 5);
    REQUIRE(book.getVolumeAtPrice(100.0, Side::Sell) == 0);
}

TEST_CASE("Cancel removes order from book") {
    Book book;

    book.placeOrder(std::make_unique<Order>(1, Side::Buy, Type::Limit, 100.0, 10, "B"));
    book.cancelOrder(1);

    REQUIRE(book.getVolumeAtPrice(100.0, Side::Buy) == 0);
}

TEST_CASE("Cancel nonexistent order is safe") {
    Book book;
    REQUIRE_NOTHROW(book.cancelOrder(999));
}

TEST_CASE("Price level removed when empty") {
    Book book;

    book.placeOrder(std::make_unique<Order>(1, Side::Sell, Type::Limit, 100.0, 5, "S"));
    book.placeOrder(std::make_unique<Order>(2, Side::Buy,  Type::Limit, 100.0, 5, "B"));

    REQUIRE(book.getVolumeAtPrice(100.0, Side::Sell) == 0);
}
