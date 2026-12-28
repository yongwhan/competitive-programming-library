// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/mst_edge_queries.hpp"

namespace {

cp::UndirectedWeightedEdge read_weighted_edge() {
    std::size_t a, b;
    std::int64_t weight;
    std::cin >> a >> b >> weight;
    return {a - 1, b - 1, weight};
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    std::cin >> n >> m;
    std::vector<cp::UndirectedWeightedEdge> edges;
    edges.reserve(m);
    for (std::size_t i = 0; i < m; ++i) edges.push_back(read_weighted_edge());
    for (auto answer : cp::forced_mst_edge_costs(n, edges)) std::cout << answer << '\n';
}
