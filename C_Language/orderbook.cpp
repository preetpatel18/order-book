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

void OrderBook::printOrder(const Order &order)
{
}
