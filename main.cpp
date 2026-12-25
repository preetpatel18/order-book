#include <iostream>  

#include "orderbook/orderbook.h"


int main() {
    OrderBook ob;
    std::cout << "Adding Orders..." << std::endl;
    ob.addOrder(Side::Buy, OrderType::Limit, 100, 10);
    ob.addOrder(Side::Sell, OrderType::Limit, 101, 30);
    ob.addOrder(Side::Buy, OrderType::Limit, 102, 20);
    ob.addOrder(Side::Buy, OrderType::Limit, 103, 10);

    std::cout << "Printing Orders..." << std::endl;
    ob.printOrders();

    return 0;
}