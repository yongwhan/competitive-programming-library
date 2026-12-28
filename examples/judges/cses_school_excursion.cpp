// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "dynamic-programming/bounded_selection.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    std::cin >> n >> m;
    std::vector<std::pair<std::size_t, std::size_t>> edges(m);
    for (auto& [a, b] : edges) {
        std::cin >> a >> b;
        --a;
        --b;
    }
    std::cout << cp::component_group_sizes(n, edges) << '\n';
}
