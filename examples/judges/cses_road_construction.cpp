// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>

#include "data-structures/disjoint_set.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t cities, roads;
    if (!(std::cin >> cities >> roads)) return 0;
    cp::DisjointSet components(cities);
    std::size_t count = cities, largest = 1;
    for (std::size_t i = 0; i < roads; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        if (components.unite(a - 1, b - 1)) {
            --count;
            largest = std::max(largest, components.component_size(a - 1));
        }
        std::cout << count << ' ' << largest << '\n';
    }
}
