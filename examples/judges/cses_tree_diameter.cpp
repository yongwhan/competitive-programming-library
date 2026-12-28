// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>

#include "graphs/unweighted_graph.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count;
    if (!(std::cin >> count)) return 0;
    cp::AdjacencyList tree(count);
    for (std::size_t i = 1; i < count; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        tree[a - 1].push_back(b - 1);
        tree[b - 1].push_back(a - 1);
    }

    const auto first = cp::breadth_first_distances(tree, 0);
    const auto endpoint = static_cast<std::size_t>(
        std::max_element(first.begin(), first.end()) - first.begin());
    const auto second = cp::breadth_first_distances(tree, endpoint);
    std::cout << **std::max_element(second.begin(), second.end()) << '\n';
}
