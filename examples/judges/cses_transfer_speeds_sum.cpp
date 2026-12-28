// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>
#include <algorithm>

#include "graphs/minimum_spanning_forest.hpp"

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

    std::size_t n;
    std::cin >> n;
    std::vector<cp::UndirectedWeightedEdge> edges;
    for (std::size_t i = 1; i < n; ++i) edges.push_back(read_weighted_edge());
    std::sort(edges.begin(), edges.end(), [](const auto& a, const auto& b) { return a.weight > b.weight; });
    cp::DisjointSet components(n);
    std::int64_t answer = 0;
    for (const auto& [a, b, weight] : edges) {
        answer += weight * static_cast<std::int64_t>(components.component_size(a)) *
            static_cast<std::int64_t>(components.component_size(b));
        components.unite(a, b);
    }
    std::cout << answer << '\n';
}
