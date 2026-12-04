# Order book:
This is my mind map onto what I am going to be trying to implement as an order book. I already had done some research before hand however, this is me listing them out. I am going to be implementing this in C++ and OCaml. Once I am done with C++, it will be interactive with tests. so we can be for sure onto what's going on. Good Luck understanding my 3 AM caffeinated code! 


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

Finding best Bids & asks
- Cached best price pointer: Keep the best bids and best ask in a variable and update them only when a level empties or a better price arrives.
- Bitmap / Bitset scan: Mark each non-empty price level with one bit, then find the next active level with CPU instructions such as ctz/clz (I think it's built in). Taking O(1) per 64 levels.
- Hierarchical bitmaps (van emde boas style): Several layers of bitmap find the next price in O(log log U) where U is the size of the price range.

