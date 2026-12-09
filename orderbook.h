#ifndef ORDERBOOK_H
#define ORDERBOOK_H
        
#include <vector>
#include <iostream>

#include "order.h"
using OrderIterator = std::vector<Order>::iterator;

class OrderBook {
    public: 
        OrderBook() = default;
        void addOrder(Side side, int orderId, OrderType type, int32_t price, int quantity);
        void cancelOrder(int orderId);
        void matchOrders();
        void printOrders();

    private:
        std::vector<Order> _bids;
        std::vector<Order> _asks;
        OrderIterator findMatch(OrderIterator orderIt, int quantity, bool fulMatch = false);
        void executeOrder(OrderIterator &order, OrderIterator &matchIt);
        void printOrder(Order& order);

};

#endif // ORDERBOOK_H