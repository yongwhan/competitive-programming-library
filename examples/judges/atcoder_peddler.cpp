// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

#include "graphs/dag_shortest_paths.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t towns, roads;
    if (!(std::cin >> towns >> roads)) {
        return 0;
    }
    std::vector<std::int64_t> price(towns);
    for (auto& value : price) {
        std::cin >> value;
    }
    std::vector<std::vector<cp::DagEdge>> graph(towns + 1);
    const auto start = towns;
    for (std::size_t i = 0; i < roads; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        --from;
        --to;
        // Starting with this road charges the purchase price. Later roads are free.
        graph[start].push_back({to, price[from]});
        graph[from].push_back({to, 0});
    }
    const auto buy = cp::dag_shortest_paths(graph, start);
    auto profit = std::numeric_limits<std::int64_t>::min();
    for (std::size_t town = 0; town < towns; ++town) {
        if ((*buy)[town]) {
            profit = std::max(profit, price[town] - *(*buy)[town]);
        }
    }
    std::cout << profit << '\n';
}
