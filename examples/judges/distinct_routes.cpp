// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "graphs/flow_decomposition.hpp"
#include "graphs/flow_network.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, edges;
    if (!(std::cin >> vertices >> edges)) {
        return 0;
    }
    cp::FlowNetwork network(vertices);
    std::vector<cp::FlowArc> arcs;
    std::vector<cp::FlowNetwork::ArcHandle> handles;
    arcs.reserve(edges);
    handles.reserve(edges);
    for (std::size_t i = 0; i < edges; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        --from;
        --to;
        arcs.push_back({from, to, 0});
        handles.push_back(network.add_arc(from, to, 1));
    }

    const auto flow = network.send(0, vertices - 1);
    for (std::size_t i = 0; i < edges; ++i) {
        arcs[i].flow = network.flow_on(handles[i]);
    }
    const auto result = cp::decompose_flow(vertices, arcs, 0, vertices - 1);
    std::cout << flow << '\n';
    for (const auto& path : result.paths) {
        // In a unit-capacity graph each path has one unit of flow.
        std::cout << path.arcs.size() + 1 << "\n1";
        for (const auto arc : path.arcs) {
            std::cout << ' ' << arcs[arc].to + 1;
        }
        std::cout << '\n';
    }
}
