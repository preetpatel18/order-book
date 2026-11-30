#include <cstdint>
#ifndef ORDER_H
#define ORDER_H

enum Side {
    BID, 
    SELL
};

enum Type {
    LIMIT, 
    MARKET
};

class Order {
    public:
        Order(Side side, int32_t price, uint32_t quantity, uint16_t orderId);
        
        // GETTERS
        Side getSide();
        int32_t getPrice();
        uint64_t getQuantity();
        uint32_t getOrderID();

        // SETTERS
        void setSide(Side side);
        void setPrice(int32_t price);
        void setQuantity(uint64_t quantity);
        void setOrderID(uint32_t id);
        

    private:
        Side side_;
        int32_t price_;
        uint32_t quantity_;
        uint16_t orderID_;
};


#endif ORDER_H