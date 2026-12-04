# Order book:

Two sides: 
- Bids (buy order): highest price to lowest. Lowest entry is best bid
- Asks (sell order): lowest price to highest. Top entry is best ask

For each listing we need:
- Price
- Quantity
- Order: Limit Order vs Market Order
- Order Type: Bid or Asks
- Time Stamps

Techniques to consider

Storing Price Level
- Price-index array O(1) of insert, cancel, lookup. Prices are turned into integer ticks and used as array indices.
- Red-Black-Tree / AVL tree (std::map) O(log n). Keep prices levels in order, so it handles any price range.
- B-tree/B+tree O(log n) Cache friendly. Packs many keys into each node. makes it easier to use of cache than a binary tree
- Binary Heap - Priority Queue. O(1) to read the best price and O(log n) to insert. Cancels are slow unless you add lazy definition
- Sorted Vector (easy IMO) with the best price at the end O(1) at the best price, and O(n) worst case. Most actitivity happens at the best price. So in theory, practice this often beats tree because the data sits together in memory.

