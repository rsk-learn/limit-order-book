#include "Book.h"
#include <algorithm>

void Book::placeOrder(std::unique_ptr<Order> order) 
{
        Order &curr = *order;
        orders_[curr.getId()] = std::move(order);

        if (curr.getSide() == Side::Buy) {
                matchBuy(curr);
        }

        else {
                matchSell(curr);
        }

        if (curr.getVolume() == 0 || curr.getType() == Type::Market) {
                orders_.erase(curr.getId());
                return;
        }

        auto& side = (curr.getSide() == Side::Buy) ?
                     bids_ 
                     :
                     asks_;

        auto& level = side[curr.getPrice()];
        level.orders.push_back(&curr);
        level.levelVolume += curr.getVolume();



} 

void Book::matchBuy(Order &order) 
{
        while (order.getVolume() > 0 && !asks_.empty()) {
                auto bestAsk = asks_.begin();

                if (order.getType() == Type::Limit && order.getPrice() < bestAsk->first) {
                        break;
                }

                auto &level = bestAsk->second;
                Order *ask = level.orders.front();

                int tradeVolume = std::min(order.getVolume(), ask->getVolume());

                order.reduceVolume(tradeVolume);
                ask->reduceVolume(tradeVolume);
                level.levelVolume -= tradeVolume;

                if (ask->getVolume() == 0) {
                        level.orders.pop_front();
                        orders_.erase(ask->getId());
                }

                if (level.orders.empty()) {
                        asks_.erase(bestAsk);
                }
        }
}

void Book::matchSell(Order &order) 
{
        while (order.getVolume() > 0 && !bids_.empty()) {
                auto bestBid = std::prev(bids_.end());

                if (order.getType() == Type::Limit && order.getPrice() < bestBid->first) {
                        break;
                }

                auto &level = bestBid->second;
                Order *bid = level.orders.front();

                int tradeVolume = std::min(order.getVolume(), bid->getVolume());

                order.reduceVolume(tradeVolume);
                bid->reduceVolume(tradeVolume);
                level.levelVolume -= tradeVolume;

                if (bid->getVolume() == 0) {
                        level.orders.pop_front();
                        orders_.erase(bid->getId());
                }

                if (level.orders.empty()) {
                        bids_.erase(bestBid);
                }
        }
}

void Book::cancelOrder(int orderID) noexcept
{
        auto it = orders_.find(orderID);
        if (it == orders_.end()) return;

        Order* order = it->second.get();
        auto& side = (order->getSide() == Side::Buy) ?
                     bids_ 
                     :
                     asks_;

        auto levelIt = side.find(order->getPrice());

        if (levelIt != side.end()) {
                auto &level = levelIt->second;
                level.orders.remove(order);
                level.levelVolume -= order->getVolume();

                if (level.orders.empty()) {
                        side.erase(levelIt);
                }
        }

        orders_.erase(it);

}

int Book::getVolumeAtPrice(double price, Side side) const noexcept
{
        const auto& book = (side == Side::Buy) ?
                     bids_ 
                     :
                     asks_;
        
        auto it = book.find(price);

        if (it == book.end()) {
                return 0;
        }

        return it->second.levelVolume;
}



// void Book::placeOrder(std::shared_ptr<Order> order) 
// {
//         double price = order->getPrice();

//         if (order->getSide() == Side::buy) {
                
//                 while (order->getVolume() > 0 && !asks_.empty() && price >= asks_.begin()->first) {

//                         std::shared_ptr<Order> currentAsk = asks_.begin()->second.front();

//                         double tradePrice = currentAsk->getPrice();
//                         int tradeVolume = std::min(order->getVolume(), currentAsk->getVolume());

//                         order->adjVolume(-tradeVolume);
//                         currentAsk->adjVolume(-tradeVolume);

//                         std::cout << "Order made by " << currentAsk->getClient() 
//                                   << ", taken by " << order->getClient() 
//                                   << ", " << tradeVolume 
//                                   << " shares @ $" << tradePrice << "\n";
                        
//                         if (currentAsk->getVolume() == 0) {
//                                 cancelOrder(currentAsk->getOrderID());
//                         }

//                         askVols_[tradePrice] -= tradeVolume;

//                 }

//                 if (order->getVolume() > 0) {
//                         orderMap_[order->getOrderID()] = order;
//                         bids_[price].push_back(order);
//                         buyVols_[price] += order->getVolume();
//                 }
//         }

//         else {
//                 while (order->getVolume() > 0 && !bids_.empty() && price <= bids_.begin()->first) {

//                         std::shared_ptr<Order> currentBuy = bids_.begin()->second.front();

//                         double tradePrice = currentBuy->getPrice();
//                         int tradeVolume = std::min(order->getVolume(), currentBuy->getVolume());

//                         order->adjVolume(-tradeVolume);
//                         currentBuy->adjVolume(-tradeVolume);

//                         std::cout << "Order made by " << currentBuy->getClient() 
//                                   << ", taken by " << order->getClient() 
//                                   << ", " << tradeVolume 
//                                   << " shares @ $" << tradePrice << "\n";
                        
//                         if (currentBuy->getVolume() == 0) {
//                                 cancelOrder(currentBuy->getOrderID());
//                         }

//                         buyVols_[tradePrice] -= tradeVolume;

//                         /* TODO, remove key value pair if volume is zero from both ask maps*/

//                 }

//                 if (order->getVolume() > 0) {
//                         orderMap_[order->getOrderID()] = order;
//                         asks_[price].push_back(order);
//                         askVols_[price] += order->getVolume();
//                 }
//         }
// } 


// void Book::cancelOrder(int orderID) 
// {
//         auto it = orderMap_.find(orderID);
//         if (it == orderMap_.end()) {
//                 return;
//         }

//         auto order = it->second;
//         Side side = order->getSide();
//         double price = order->getPrice();
//         int volume = order->getVolume();

//         // std::shared_ptr<Order> order = orderMap_[orderID];
//         // double price = orderMap_[orderID]->getPrice();
//         // int volume = orderMap_[orderID]->getVolume();
//         // std::list<std::shared_ptr<Order>>::iterator it;


//         if (side == Side::buy) {
//                 bids_[price].remove(order);
//                 buyVols_[price] -= volume;

//                 if (bids_[price].empty()) {
//                         bids_.erase(price);
//                         buyVols_.erase(price);
//                 }
//         }

//         else {
//                 asks_[price].remove(order);
//                 askVols_[price] -= volume;

//                 if (asks_[price].empty()) {
//                         asks_.erase(price);
//                         askVols_.erase(price);
//                 }
//         }

//         orderMap_.erase(it);

// }
