// SPDX-License-Identifier: MIT
#include <iostream>
#include <utility>
#include <vector>

#include "graphs/biconnectivity.hpp"
#include "graphs/vertex_biconnected_blocks.hpp"
#include "graphs/vertex_blocks.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, count;
    if (!(std::cin >> vertices >> count)) {
        return 0;
    }
    std::vector<std::pair<std::size_t, std::size_t>> edges(count);
    for (auto& [a, b] : edges) {
        std::cin >> a >> b;
    }
    const auto result = cp::biconnectivity(vertices, edges);
    const auto& groups = result.vertex_blocks;
    std::cout << groups.size() << '\n';
    for (const auto& group : groups) {
        std::cout << group.size();
        for (const auto vertex : group) {
            std::cout << ' ' << vertex;
        }
        std::cout << '\n';
    }
}
