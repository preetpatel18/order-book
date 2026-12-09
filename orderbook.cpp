#include <orderbook.h>

// ik this is incorrect -> Need to be able to use execute order and set everything up!
void OrderBook::addOrder(Side side, int orderId, OrderType type, int32_t price, int quantity)
{
    Order order (side, type, price, quantity);
    
    if (side == Side::Buy) {
        _bids.push_back(order);
    } else {
        _asks.push_back(order);
    }
}

// Could be Simpler
void OrderBook::cancelOrder(int orderId)
{
    bool found = false;
    if (!_bids.empty()) {
        for (int i = 0; i < _bids.size(); i++) {
            if (_bids[i].getOrderID() == orderId) {
                _bids.erase(_bids.begin() + i);
                found = true;
                break;
            }
        }
    }
    if (!_asks.empty() && !found) {
        for (int i = 0; i < _asks.size(); i++) {
            if (_asks[i].getOrderID() == orderId) {
                _asks.erase(_asks.begin() + i);
                found = true;
                break;
            }
        }
    }

    if (!found) {
        std::cerr << "Order ID " << orderId << " not found." << std::endl;
    }
}

void OrderBook::matchOrders()
{

}

void OrderBook::printOrders()
{
    for (auto &bid : _bids) {
        printOrder(bid);
    }

    for (auto &ask : _asks) {
        printOrder(ask);
    }
}

// Private helper Functions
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
