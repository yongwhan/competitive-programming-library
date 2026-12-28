// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>
#include <utility>

#include "trees/marked_tree_queries.hpp"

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

    std::size_t n, d;
    std::cin >> n >> d;
    cp::AdjacencyList graph(n);
    for (std::size_t i = 0; i + 1 < n; ++i) {
        const auto [a, b] = read_edge();
        graph[a].push_back(b);
        graph[b].push_back(a);
    }

    const auto offices = cp::maximum_separated_tree_vertices(graph, d);
    std::cout << offices.size() << '\n';
    print_list(offices, 1);
}
