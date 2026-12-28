// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>
#include <utility>

#include "graphs/edge_orientation.hpp"

namespace {

std::pair<std::size_t, std::size_t> read_edge() {
    std::size_t a, b;
    std::cin >> a >> b;
    return {a - 1, b - 1};
}

template<class Range>
void print_edges(const Range& edges) {
    for (const auto& [a, b] : edges) std::cout << a + 1 << ' ' << b + 1 << '\n';
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    std::cin >> n >> m;
    std::vector<std::pair<std::size_t, std::size_t>> edges;
    edges.reserve(m);
    for (std::size_t i = 0; i < m; ++i) edges.push_back(read_edge());

    const auto answer = cp::even_outdegree_orientation(n, std::move(edges));
    if (answer) print_edges(*answer);
    else std::cout << "IMPOSSIBLE\n";
}
