#ifndef ORDER_H
#define ORDER_H

#include <cstdint>

enum class Side {
    Buy, Sell
}; // Bids, Asks

enum class OrderType {
    Limit,
    Market, 
    GoodTillCanceled, 
    FillOrKill_Limit
};

class Order {
    public:
        Order(Side side, OrderType orderType ,int32_t price, uint32_t quantity);
        
        // GETTERS
        Side getSide();
        OrderType getOrderType();
        int32_t getPrice();
        uint64_t getQuantity();
        uint32_t getOrderID();

        // SETTERS
        void setSide(Side side);
        void setOrderType(OrderType orderType);
        void setPrice(int32_t price);
        void setQuantity(uint64_t quantity);
        void setOrderID(uint32_t id);
        

    private:
        // to create a new order with a unique next id
        static inline int nextOrderID = 0;

        Side side_;
        OrderType orderType_;
        int32_t price_;
        uint32_t quantity_;
        uint16_t orderID_;
        
};


#endif