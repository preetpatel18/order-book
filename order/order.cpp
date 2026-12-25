#include "order.h"

Order::Order(Side side, OrderType orderType, uint64_t price, uint32_t quantity)
    : side_(side)
    , orderType_(orderType)
    , price_(price)
    , quantity_(quantity)
    , orderID_( nextOrderID++ ) {}
        
// GETTERS
Side Order::getSide() 
{ 
    return side_; 
}

OrderType Order::getOrderType()
{
    return orderType_;
}

uint64_t Order::getPrice() 
{ 
    return price_; 
}

uint64_t Order::getQuantity() 
{ 
    return quantity_; 
}

uint32_t Order::getOrderID() 
{ 
    return orderID_; 
}

// SETTERS
void Order::setSide(Side side) 
{ 
    side_ = side; 
}

void Order::setOrderType(OrderType orderType)
{
    orderType_ = orderType;
}

void Order::setPrice(uint64_t price) 
{ 
    price_ = price; 
}

void Order::setQuantity(uint64_t quantity) 
{ 
    quantity_ = quantity; 
}

void Order::setOrderID(uint32_t id) 
{ 
    orderID_ = id; 
}
