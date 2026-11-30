#include <stdio.h>  
#include <cstdint>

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
        Order(Side side, int32_t price, uint32_t quantity, uint16_t orderId)
            : side_(side)
            , price_(price)
            , quantity_(quantity)
            , orderID_(orderId) {}
        
        // GETTERS
        Side getSide() { return side_; }
        int32_t getPrice() { return price_; }
        uint64_t getQuantity() { return quantity_; }
        uint32_t getOrderID() { return orderID_; }

        // SETTERS
        void setSide(Side side) { side_ = side; }
        void setPrice(int32_t price) { price_ = price; }
        void setQuantity(uint64_t quantity) { quantity_ = quantity; }
        void setOrderID(uint32_t id) { orderID_ = id; }
        

    private:
        Side side_;
        int32_t price_;
        uint32_t quantity_;
        uint16_t orderID_;
};


int main() {
    return 0;
}