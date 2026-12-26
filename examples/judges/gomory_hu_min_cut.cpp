// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "graphs/gomory_hu_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // P4897 specifies the last vertex label, so there are n + 1 vertices.
    std::size_t n, edges;
    if (!(std::cin >> n >> edges)) {
        return 0;
    }
    std::vector<cp::GomoryHuEdge> graph(edges);
    for (auto& [from, to, capacity] : graph) {
        std::cin >> from >> to >> capacity;
    }

    const cp::GomoryHuTree tree(n + 1, graph);
    std::size_t queries;
    std::cin >> queries;
    for (std::size_t i = 0; i < queries; ++i) {
        std::size_t u, v;
        std::cin >> u >> v;
        std::cout << tree.min_cut(u, v) << '\n';
    }
}
