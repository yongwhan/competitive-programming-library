// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "graphs/edge_indexed_cycle.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, count;
    if (!(std::cin >> vertices >> count)) return 0;
    std::vector<std::pair<std::size_t, std::size_t>> edges(count);
    for (auto& [from, to] : edges) std::cin >> from >> to;

    const auto cycle = cp::find_edge_indexed_cycle(vertices, edges, false);
    if (!cycle) {
        std::cout << "-1\n";
        return 0;
    }
    const auto length = cycle->vertices.size();
    std::cout << length << '\n';
    for (std::size_t i = 0; i < length; ++i) std::cout << cycle->vertices[i] << (i + 1 == length ? '\n' : ' ');
    for (std::size_t i = 0; i < length; ++i) std::cout << cycle->edge_ids[i] << (i + 1 == length ? '\n' : ' ');
}
