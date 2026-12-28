// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/shortest_paths.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    std::cin >> n >> m;
    std::vector<std::uint64_t> costs(m);
    for (auto& cost : costs) std::cin >> cost;
    std::vector<std::vector<cp::WeightedEdge>> graph(n + m);
    for (std::size_t i = 0; i < m; ++i) {
        std::size_t k;
        std::cin >> k;
        while (k-- > 0) {
            std::size_t city;
            std::cin >> city;
            --city;
            graph[city].push_back({n + i, costs[i]});
            graph[n + i].push_back({city, 0});
        }
    }
    const auto distance = cp::shortest_paths(graph, 0);
    for (std::size_t city = 0; city < n; ++city) {
        if (city != 0) std::cout << ' ';
        std::cout << *distance[city];
    }
    std::cout << '\n';
}
