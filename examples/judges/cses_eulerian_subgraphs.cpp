// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "data-structures/disjoint_set.hpp"
#include "mathematics/modular_power.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    cp::DisjointSet components(n);
    std::size_t free_edges = 0;
    for (std::size_t i = 0; i < m; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        if (!components.unite(a - 1, b - 1)) ++free_edges;
    }
    // Each non-forest edge selects a fundamental cycle independently.
    std::cout << cp::modular_power<1'000'000'007>(2, free_edges) << '\n';
}
