#include <orderbook.h>

void OrderBook::addOrder(const Order &order)
{
}

void OrderBook::cancelOrder(int orderId)
{
}

void OrderBook::matchOrders()
{
}

void OrderBook::printOrders()
{
}

OrderIterator OrderBook::findMatch(OrderIterator orderIt, int quantity, bool fulMatch)
{
    return OrderIterator();
}

void OrderBook::executeOrder(OrderIterator &order, OrderIterator &matchIt)
{
}

void OrderBook::printOrder(Order &order)
{
    std::cout << "Order ID: " << order.getOrderID()
              << ", Type: " << static_cast<int>(order.getOrderType())
              << ", Side: " << (order.getSide() == Side::Buy ? "BUY" : "SELL")
              << ", Price: " << order.getPrice()
              << ", Quantity: " << order.getQuantity()
              << std::endl;
}
