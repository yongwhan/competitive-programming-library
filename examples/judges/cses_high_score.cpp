// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/bellman_ford.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t rooms, tunnels;
    if (!(std::cin >> rooms >> tunnels)) return 0;
    std::vector<cp::BellmanFordEdge> edges;
    edges.reserve(tunnels);
    for (std::size_t i = 0; i < tunnels; ++i) {
        std::size_t from, to;
        std::int64_t score;
        std::cin >> from >> to >> score;
        edges.push_back({from - 1, to - 1, -score});
    }
    const auto result = cp::bellman_ford(rooms, edges, 0);
    std::cout << (result.negative_infinite.back() ? -1 : -*result.distance.back()) << '\n';
}
