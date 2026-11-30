#include "order.h";


Order::Order(Side side, int32_t price, uint32_t quantity, uint16_t orderId)
    : side_(side)
    , price_(price)
    , quantity_(quantity)
    , orderID_(orderId) {}
        
// GETTERS
Side Order::getSide() 
{ 
    return side_; 
}

int32_t Order::getPrice() 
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

void Order::setPrice(int32_t price) 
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
