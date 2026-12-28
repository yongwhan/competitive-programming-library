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

    std::size_t n, m, q;
    std::cin >> n >> m >> q;
    std::vector<cp::UndirectedWeightedEdge> edges;
    edges.reserve(m);
    for (std::size_t i = 0; i < m; ++i) edges.push_back(read_weighted_edge());

    std::vector<std::vector<std::size_t>> sets(q);
    for (auto& set : sets) {
        std::size_t count;
        std::cin >> count;
        set.resize(count);
        for (auto& edge : set) { std::cin >> edge; --edge; }
    }
    for (auto answer : cp::mst_edge_sets(n, edges, sets)) std::cout << (answer ? "YES\n" : "NO\n");
}
