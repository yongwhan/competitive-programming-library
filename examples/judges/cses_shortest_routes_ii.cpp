// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/floyd_warshall.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t cities, roads, queries;
    if (!(std::cin >> cities >> roads >> queries)) {
        return 0;
    }
    std::vector<cp::BellmanFordEdge> edges;
    edges.reserve(2 * roads);
    for (std::size_t i = 0; i < roads; ++i) {
        std::size_t a, b;
        std::int64_t length;
        std::cin >> a >> b >> length;
        edges.push_back({a - 1, b - 1, length});
        edges.push_back({b - 1, a - 1, length});
    }
    const auto result = cp::floyd_warshall(cities, edges);
    for (std::size_t i = 0; i < queries; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        std::cout << result.distance[a - 1][b - 1].value_or(-1) << '\n';
    }
}
