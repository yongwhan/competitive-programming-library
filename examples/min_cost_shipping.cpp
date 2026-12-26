// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "graphs/min_cost_flow.hpp"

int main() {
    constexpr std::size_t warehouse = 0, depot = 1, customer = 2;
    cp::MinCostFlow shipping(3);
    const auto to_depot = shipping.add_arc(warehouse, depot, 2, 1);
    const auto from_depot = shipping.add_arc(depot, customer, 2, 1);
    const auto direct = shipping.add_arc(warehouse, customer, 3, 5);

    const auto shipment = shipping.send_exact(warehouse, customer, 3);
    if (!shipment) {
        return 1;
    }
    std::cout << "Depot route " << shipment->flow[to_depot] << ' ' << shipment->flow[from_depot] << '\n';
    std::cout << "Direct route " << shipment->flow[direct] << '\n';
    std::cout << "Total cost " << shipping.total_cost<std::int64_t>(*shipment) << '\n';
}
