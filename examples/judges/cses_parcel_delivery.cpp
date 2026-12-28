// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "graphs/min_cost_max_flow.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::int64_t k;
    if (!(std::cin >> n >> m >> k)) return 0;
    cp::MinCostMaxFlow graph(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::int64_t cap, cost;
        std::cin >> u >> v >> cap >> cost;
        graph.add_arc(u-1,v-1,cap,cost);
    }
    auto sent = graph.send(0,n-1,k);
    std::cout << (sent && sent->flow == k ? sent->cost : -1) << '\n';
}
