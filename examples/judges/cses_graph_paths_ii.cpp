// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>
#include <utility>

#include "mathematics/fixed_walk_cost.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, k;
    if (!(std::cin >> n >> m >> k)) return 0;
    cp::WalkCostMatrix graph(n, std::vector<std::int64_t>(n, cp::fixed_walk_inf));
    for (int i = 0; i < m; ++i) {
        int from, to;
        std::int64_t cost;
        std::cin >> from >> to >> cost;
        auto& cell = graph[from - 1][to - 1];
        cell = std::min(cell, cost);
    }
    const auto distance = cp::fixed_walk_costs(std::move(graph), 0, k);
    std::cout << (distance.back() == cp::fixed_walk_inf ? -1 : distance.back()) << '\n';
}
