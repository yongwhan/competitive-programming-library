// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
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

template<class Range>
void print_list(const Range& values, int offset = 0) {
    bool first = true;
    for (const auto value : values) {
        if (!first) std::cout << ' ';
        std::cout << (value + offset);
        first = false;
    }
    std::cout << '\n';
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    std::cin >> n >> m;
    std::vector<std::vector<cp::WeightedEdge>> graph(n);
    for (std::size_t i = 0; i < m; ++i) {
        const auto [a, b] = read_edge();
        std::uint64_t weight;
        std::cin >> weight;
        graph[a].push_back({b, weight});
    }
    const auto cities = cp::unavoidable_shortest_route_vertices(graph, 0, n - 1);
    std::cout << cities.size() << '\n';
    print_list(cities, 1);
}
