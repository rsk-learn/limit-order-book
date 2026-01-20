#include <iostream>
#include "Order.h"
#include "Book.h"


int main() {
        
       Book book;

       book.placeOrder(std::make_unique<Order>(
                1, Side::Sell, Type::Limit, 100.0, 10, "Alice"));

       book.placeOrder(std::make_unique<Order>(
                2, Side::Buy, Type::Limit, 100.0, 5, "Bob"));

       std::cout << "Remaining sell volume @100: "
                 << book.getVolumeAtPrice(100.0, Side::Sell)
                 << "\n";

        return 0;
}