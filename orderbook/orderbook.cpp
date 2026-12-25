#include "orderbook.h"


// n = orders on one side of teh book, k = orders filled by one incoming order.
// The best order is kept at the BACK
// _bids: prices ascending _ask: prices descending


namespace {
    // BINARY SEARCH: Find the index where an order with the given price should be inserted.
    // O(log n) time complexity, Space O(1)
    int findInsertIndex (std::vector<Order>& book, int32_t price, Side side) { 
        int low = 0;
        int high = book.size();
        
        while (low < high) {
            int mid = low + (high - low) / 2;
            int32_t midPrice = book[mid].getPrice();

            bool worse = side == Side::Buy ? midPrice < price : midPrice > price;

            if(worse) low = mid+1;
            else high = mid;
        }
        return low;
    }


    // INSERTION (one step of insertion sort))
    // O(n) Time Complexity, Space: O(1)
    void insertSorted(std::vector<Order>& book, Order order) {
        int t = findInsertIndex(book, order.getPrice(), order.getSide());
        book.push_back(order);

        for (int i = book.size()-1; i > t; --i) {
            Order temp = book[i];
            book[i] = book[i-1];
            book[i-1] = temp;
        }
    }

    // LINEAR SEARCH. Time: O(n), Space: O(1)
    // IDs are not sorted (the book is sorted by price), so check one by one.
    int findById(std::vector<Order>& book, uint32_t id) {
        for (int i = 0; i < (book.size()); ++i) {
            if (book[i].getOrderID() == id) return i;
        }
        return -1;
    }

    // MAXIMUM SEARCH. Time: O(n), Space: O(1)
    int findNewest(std::vector<Order>& book) {
        int newest = -1;
        for (int i = 0; i < static_cast<int>(book.size()); ++i) {
            if (newest == -1 || book[i].getOrderID() > book[newest].getOrderID()) {
                newest = i;
            }
        }
        return newest;
    }
    
    // Can the incoming order trade with the resting one? Time: O(1)
    bool crosses(Order& incoming, Order& resting) {
        return incoming.getSide() == Side::Buy
            ? incoming.getPrice() >= resting.getPrice()
            : incoming.getPrice() <= resting.getPrice();
    }
}

// ik this is incorrect -> Need to be able to use execute order and set everything up!
void OrderBook::addOrder(Side side, OrderType type, int32_t price, int quantity)
{
    if (quantity <= 0) {
        std::cout << "Quantity must be greater than zero." << std::endl;
        return;
    }

    if (type == OrderType::Market) {
        price = side == Side::Buy ? INT32_MAX : INT32_MIN;
    }
    insertSorted(side == Side::Buy ? _bids : _asks, Order(side, type, price, quantity));
    matchOrders();
}

// Could be Simpler
void OrderBook::cancelOrder(int orderId)
{
    int index = findById(_bids, orderId);
    if(index != -1) {
        _bids.erase(_bids.begin() + index);
        std::cout << "Order ID " << orderId << " canceled from bids." << std::endl;
        return;
    }

    index = findById(_asks, orderId);
    if(index != -1) {
        _asks.erase(_asks.begin() + index);
        std::cout << "Order ID " << orderId << " canceled from asks." << std::endl;
        return;
    }

    std::cerr << "Order ID " << orderId << " not found." << std::endl;
}

// GREEDY MATCHING ALGORITHM
void OrderBook::matchOrders()
{
    int bid = findNewest(_bids);
    int ask = findNewest(_asks);
    if(bid == -1 && ask == -1) return;

    // new order can have match
    bool isBid = ask == -1 || (bid != -1 && _bids[bid].getOrderID() >= _asks[ask].getOrderID());

    std::vector<Order>& ownBook = isBid ? _bids : _asks;
    std::vector<Order>& otherBook = isBid ? _asks : _bids;
    OrderIterator order = ownBook.begin() + (isBid ? bid : ask);

    // Check if the order is a Fill or Kill limit order
    bool fillOrKill = order -> getOrderType() == OrderType::FillOrKill_Limit;

    while(order -> getQuantity() > 0) {
        OrderIterator match = findMatch(order, order -> getQuantity(), fillOrKill);
        if(match == otherBook.end()) break;
        executeOrder(order, match); 
    }

    // Only Limit Orders may stay in the book
    if(order -> getQuantity() > 0 || order -> getOrderType() != OrderType::Limit) {
        ownBook.erase(order);
    }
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

// Find Match:
/*
    This function searches for a matching order for the given order iterator.
    It looks for an order with the specified quantity.
    If fulMatch is true, it requires a full match of the quantity.
    Returns an iterator to the matching order if found, otherwise returns an invalid iterator.
*/
OrderIterator OrderBook::findMatch(OrderIterator orderIt, int quantity, bool fulMatch)
{
    // Market Order
    
    // Limit Order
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
