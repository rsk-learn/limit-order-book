#ifndef ORDER_H
#define ORDER_H

#include <ctime>
#include <string>

enum class Side { Buy, Sell };
enum class Type { Limit, Market };

class Order 
{
public:
        Order(int id, 
              Side side, 
              Type type,
              double price, 
              int volume, 
              std::string client);
        
        int    getId() const noexcept;
        Side   getSide() const noexcept;
        Type   getType() const noexcept;
        double getPrice() const noexcept;
        int    getVolume() const noexcept;
        
        void reduceVolume(int amount);

private:
        int              id_;
        std::time_t      timestamp_;
        Side             side_;
        Type             type_;
        double           price_;
        int              volume_;
        std::string      client_;
}; 

#endif