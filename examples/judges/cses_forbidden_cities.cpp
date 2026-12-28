// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>
#include <utility>

#include "graphs/route_connectivity.hpp"

namespace {

std::pair<std::size_t, std::size_t> read_edge() {
    std::size_t a, b;
    std::cin >> a >> b;
    return {a - 1, b - 1};
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m, q;
    std::cin >> n >> m >> q;
    std::vector<std::pair<std::size_t, std::size_t>> edges;
    edges.reserve(m);
    for (std::size_t i = 0; i < m; ++i) edges.push_back(read_edge());
    const cp::VertexAvoidance paths(n, edges);
    while (q-- > 0) {
        const auto [a, b] = read_edge();
        std::size_t forbidden;
        std::cin >> forbidden;
        std::cout << (paths.reachable(a, b, forbidden - 1) ? "YES\n" : "NO\n");
    }
}
