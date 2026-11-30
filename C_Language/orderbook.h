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
        std::vector<Order> order_;

};

#endif ORDERBOOK_H;