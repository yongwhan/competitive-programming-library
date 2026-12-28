// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/flow_decomposition.hpp"
#include "graphs/min_cost_flow.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    std::int64_t k;
    if (!(std::cin >> n >> m >> k)) return 0;
    cp::MinCostFlow network(n);
    std::vector<cp::FlowArc> arcs;
    arcs.reserve(m);
    for (std::size_t i = 0; i < m; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        network.add_arc(from - 1, to - 1, 1, 1);
        arcs.push_back({from - 1, to - 1, 0});
    }
    const auto flow = network.send_exact(0, n - 1, k);
    if (!flow) {
        std::cout << "-1\n";
        return 0;
    }
    for (std::size_t i = 0; i < m; ++i) arcs[i].flow = static_cast<std::uint64_t>(flow->flow[i]);
    const auto routes = cp::decompose_flow(n, arcs, 0, n - 1);
    std::cout << network.total_cost<std::int64_t>(*flow) << '\n';
    for (const auto& route : routes.paths) {
        std::cout << route.arcs.size() + 1 << "\n1";
        for (const auto i : route.arcs) std::cout << ' ' << arcs[i].to + 1;
        std::cout << '\n';
    }
}
