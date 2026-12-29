// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "graphs/flow_network.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t left, right, edges;
    if (!(std::cin >> left >> right >> edges)) return 0;
    const auto source = left + right, sink = source + 1;
    cp::FlowNetwork network(sink + 1);
    for (std::size_t u = 0; u < left; ++u) network.add_arc(source, u, 1);
    for (std::size_t v = 0; v < right; ++v) network.add_arc(left + v, sink, 1);
    for (std::size_t i = 0; i < edges; ++i) {
        std::size_t u, v;
        std::cin >> u >> v;
        // A minimum cut never splits an adjacency arc.
        network.add_arc(u, left + v, sink);
    }
    network.send(source, sink);
    const auto reached = network.residual_reachable(source);

    std::vector<std::size_t> chosen;
    for (std::size_t u = 0; u < left; ++u) if (reached[u]) chosen.push_back(u);
    for (std::size_t v = left; v < source; ++v) if (!reached[v]) chosen.push_back(v);

    std::cout << chosen.size() << '\n';
    for (std::size_t i = 0; i < chosen.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << chosen[i];
    }
    std::cout << '\n';
}
