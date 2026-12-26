// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "graphs/flow_network.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, edges;
    if (!(std::cin >> vertices >> edges)) {
        return 0;
    }
    cp::FlowNetwork network(vertices);
    std::vector<std::pair<std::size_t, std::size_t>> streets(edges);
    for (auto& [from, to] : streets) {
        std::cin >> from >> to;
        --from;
        --to;
        network.add_arc(from, to, 1);
        network.add_arc(to, from, 1);
    }

    const auto cut_size = network.send(0, vertices - 1);
    const auto reachable = network.residual_reachable(0);
    std::cout << cut_size << '\n';
    for (const auto& [from, to] : streets) {
        if (reachable[from] != reachable[to]) {
            std::cout << from + 1 << ' ' << to + 1 << '\n';
        }
    }
}
