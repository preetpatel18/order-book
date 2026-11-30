#ifndef ORDERBOOK_H;
#define ORDERBOOK_H;

#include <vector>

#include "order.h"

class OrderBook {
    public: 
        void addLimitOrder();
        void addMarketOrder();
        bool sellLimitOrder();
        bool sellMarketOrder();

    private:
        std::vector<Order> asks_;
        std::vector<Order> bids_;

};

#endif ORDERBOOK_H;