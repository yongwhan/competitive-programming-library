// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "graphs/eulerian_trail.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t levels, teleporters;
    if (!(std::cin >> levels >> teleporters)) return 0;
    std::vector<std::pair<std::size_t, std::size_t>> edges;
    edges.reserve(teleporters);
    for (std::size_t i = 0; i < teleporters; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        edges.emplace_back(from - 1, to - 1);
    }
    const auto tour = cp::eulerian_trail(levels, edges, cp::EulerianKind::directed, 0);
    if (!tour || tour->vertices.back() + 1 != levels) {
        std::cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (std::size_t i = 0; i < tour->vertices.size(); ++i) {
        std::cout << tour->vertices[i] + 1 << (i + 1 == tour->vertices.size() ? '\n' : ' ');
    }
}
