#include "Order.h"
#include <utility>

Order::Order(int id, 
             Side side, 
             Type type,
             double price, 
             int volume, 
             std::string client) 

        : id_(id),
          timestamp_(std::time(nullptr)),
          side_(side),
          type_(type),
          price_(price),
          volume_(volume),
          client_(std::move(client))
{}

int Order::getId() const noexcept
{
        return id_;
}

double Order::getPrice() const noexcept
{
        return price_;
}

Side Order::getSide() const noexcept
{
        return side_;
}

Type Order::getType() const noexcept
{
        return type_;
}

int Order::getVolume() const noexcept
{
        return volume_;
}

void Order::reduceVolume(int amount) 
{
        volume_ -= amount;
}
