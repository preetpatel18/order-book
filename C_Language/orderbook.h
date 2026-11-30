#ifndef ORDERBOOK_H;
#define ORDERBOOK_H;

#include <vector>

#include "order.h"

class OrderBook {
    public: 
        void addOrder();
        bool sellOrder();

    private:
        std::vector<Order> asks_;
        std::vector<Order> bids_;

};

#endif ORDERBOOK_H;