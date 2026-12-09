#include <iostream>  

#include "orderbook.h"


int main() {
    OrderBook ob;
    ob.addOrder(Side::Buy, 1, OrderType::Limit, 100, 10);
    ob.printOrders();
    ob.addOrder(Side::Sell, 1, OrderType::Limit, 101, 30);
    ob.addOrder(Side::Buy, 1, OrderType::Limit, 102, 20);
    ob.addOrder(Side::Sell, 1, OrderType::Limit, 103, 10);
    ob.printOrders();

    return 0;
}