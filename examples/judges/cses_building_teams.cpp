// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "graphs/bipartite_coloring.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t pupils, friendships;
    if (!(std::cin >> pupils >> friendships)) {
        return 0;
    }
    cp::AdjacencyList graph(pupils);
    for (std::size_t i = 0; i < friendships; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        graph[a - 1].push_back(b - 1);
        graph[b - 1].push_back(a - 1);
    }
    const auto colors = cp::bipartite_coloring(graph);
    if (!colors) {
        std::cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (std::size_t i = 0; i < pupils; ++i) {
        std::cout << (i == 0 ? "" : " ") << (*colors)[i] + 1;
    }
    std::cout << '\n';
}
