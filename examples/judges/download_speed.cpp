// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "graphs/dinic_flow.hpp"
#include "graphs/flow_network.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, edges;
    if (!(std::cin >> vertices >> edges)) {
        return 0;
    }
    cp::DinicFlow network(vertices);
    for (std::size_t i = 0; i < edges; ++i) {
        std::size_t from, to;
        std::uint64_t capacity;
        std::cin >> from >> to >> capacity;
        network.add_arc(from - 1, to - 1, capacity);
    }
    std::cout << (vertices == 1 ? 0 : network.send(0, vertices - 1)) << '\n';
}
