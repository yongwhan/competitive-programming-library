// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/strongly_connected_components.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t rooms, tunnels;
    if (!(std::cin >> rooms >> tunnels)) return 0;
    std::vector<std::int64_t> coins(rooms);
    for (auto& count : coins) std::cin >> count;
    cp::AdjacencyList graph(rooms);
    for (std::size_t i = 0; i < tunnels; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        graph[from - 1].push_back(to - 1);
    }

    const auto components = cp::strongly_connected_components(graph);
    const auto& id = components.component;
    std::vector<std::int64_t> value(components.count);
    cp::AdjacencyList dag(components.count);
    for (std::size_t from = 0; from < rooms; ++from) {
        value[id[from]] += coins[from];
        for (const auto to : graph[from]) {
            if (id[from] != id[to]) dag[id[from]].push_back(id[to]);
        }
    }
    auto best = value;
    for (std::size_t from = 0; from < components.count; ++from) {
        for (const auto to : dag[from]) {
            best[to] = std::max(best[to], best[from] + value[to]);
        }
    }
    std::cout << *std::max_element(best.begin(), best.end()) << '\n';
}
