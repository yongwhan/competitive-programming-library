// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "data-structures/disjoint_set.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t cities, roads;
    if (!(std::cin >> cities >> roads)) return 0;
    cp::DisjointSet components(cities);
    for (std::size_t i = 0; i < roads; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        components.unite(a - 1, b - 1);
    }

    std::vector<std::size_t> roots;
    for (std::size_t city = 0; city < cities; ++city) {
        if (components.find(city) == city) roots.push_back(city + 1);
    }
    std::cout << roots.size() - 1 << '\n';
    for (std::size_t i = 1; i < roots.size(); ++i) {
        std::cout << roots.front() << ' ' << roots[i] << '\n';
    }
}
