// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "trees/rerooting.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count;
    if (!(std::cin >> count)) return 0;
    std::vector<std::pair<std::size_t, std::size_t>> edges(count - 1);
    for (auto& [a, b] : edges) {
        std::cin >> a >> b;
        --a;
        --b;
    }

    const auto distances = cp::reroot_tree(
        count, edges, std::size_t{0},
        [](std::size_t a, std::size_t b) { return std::max(a, b); },
        [](std::size_t, std::size_t height) { return height; },
        [](std::size_t height, std::size_t, std::size_t) { return height + 1; });
    for (std::size_t i = 0; i < count; ++i) {
        std::cout << distances[i] << (i + 1 == count ? '\n' : ' ');
    }
}
