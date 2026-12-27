// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/directed_arborescence.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, m, root;
    if (!(std::cin >> n >> m >> root)) {
        return 0;
    }
    std::vector<cp::ArborescenceEdge> edges(m);
    for (auto& edge : edges) {
        std::cin >> edge.from >> edge.to >> edge.weight;
    }
    const auto result = cp::minimum_arborescence(n, root, edges);
    if (!result) {
        return 1;
    }
    std::int64_t weight = 0;
    for (const auto edge : *result) {
        if (edge != m) {
            weight += edges[edge].weight;
        }
    }
    std::cout << weight << '\n';
    for (std::size_t i = 0; i < n; ++i) {
        std::cout << ((*result)[i] == m ? root : edges[(*result)[i]].from)
                  << (i + 1 == n ? '\n' : ' ');
    }
}
