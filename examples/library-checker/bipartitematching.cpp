// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "graphs/hopcroft_karp.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t left_count, right_count, edges;
    if (!(std::cin >> left_count >> right_count >> edges)) {
        return 0;
    }
    cp::AdjacencyList adjacency(left_count);
    for (std::size_t i = 0; i < edges; ++i) {
        std::size_t left, right;
        std::cin >> left >> right;
        adjacency[left].push_back(right);
    }

    const auto match = cp::hopcroft_karp(adjacency, right_count);
    std::cout << match.size << '\n';
    for (std::size_t left = 0; left < left_count; ++left) {
        const auto right = match.left_to_right[left];
        if (right != right_count) {
            std::cout << left << ' ' << right << '\n';
        }
    }
}
