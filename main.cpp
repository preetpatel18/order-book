#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "orderbook/orderbook.h"

struct Row { Side side; OrderType type; int32_t price; int quantity; };

// Time: O(rows)
std::vector<Row> loadOrders(const std::string& path) {
    std::ifstream file(path);
    std::vector<Row> rows;
    std::string line, side, type, price, quantity;
    std::getline(file, line); // skip header

    while (std::getline(file, line)) {
        std::stringstream fields(line);
        std::getline(fields, side, ',');
        std::getline(fields, type, ',');
        std::getline(fields, price, ',');
        std::getline(fields, quantity, ',');

        OrderType orderType = type == "MARKET" ? OrderType::Market
                            : type == "FAK"    ? OrderType::FillAndKill_Limit
                            : type == "FOK"    ? OrderType::FillOrKill_Limit
                                               : OrderType::Limit;

        rows.push_back({side == "BUY" ? Side::Buy : Side::Sell, orderType,
                        std::stoi(price), std::stoi(quantity)});
    }
    return rows;
}

int main(int argc, char* argv[]) {
    std::vector<Row> rows = loadOrders("orders.csv");
    if (rows.empty()) {
        std::cout << "Could not load orders.csv\n";
        return 1;
    }

    OrderBook book;
    std::cout.setstate(std::ios::badbit); // hide TRADE lines while timing
    auto start = std::chrono::steady_clock::now();

    for (const Row& row : rows) {
        book.addOrder(row.side, row.type, row.price, row.quantity);
    }

    auto end = std::chrono::steady_clock::now();
    std::cout.clear();

    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    double nsPerOrder = ms * 1e6 / rows.size();
    std::cout << rows.size() << " orders in " << ms << " ms ("
              << nsPerOrder << " ns per order)\n";

    // Save a timestamped row only when asked to (make graph).
    if (argc > 1 && std::string(argv[1]) == "--record") {
        std::time_t now = std::time(nullptr);
        bool isNew = !std::ifstream("results.csv");
        std::ofstream results("results.csv", std::ios::app);
        if (isNew) results << "timestamp,orders,total_ms,ns_per_order\n";
        results << std::put_time(std::localtime(&now), "%F %T") << ','
                << rows.size() << ',' << ms << ',' << nsPerOrder << '\n';
        std::cout << "Saved to results.csv\n";
    }
}