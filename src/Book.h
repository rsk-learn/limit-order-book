#ifndef BOOK_H
#define BOOK_H

#include <map>
#include <unordered_map>
#include <list>
#include <memory>

#include "Order.h"

struct PriceLevel {
        std::list<Order*> orders;
        int levelVolume = 0;
};

class Book 
{
public: 
        void placeOrder(std::unique_ptr<Order> order);
        void cancelOrder(int id) noexcept;

        int  getVolumeAtPrice(double price, Side side) const noexcept;
private:
        using OrderMap = std::unordered_map<int, std::unique_ptr<Order>>;
        std::map<double, PriceLevel> bids_, asks_;
        
        OrderMap orders_;

        void matchBuy(Order &order);
        void matchSell(Order &order);
};

#endif