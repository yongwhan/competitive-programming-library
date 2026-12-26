// SPDX-License-Identifier: MIT
#include <iostream>

#include "data-structures/disjoint_set.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, queries;
    if (!(std::cin >> vertices >> queries)) {
        return 0;
    }
    cp::DisjointSet sets(vertices);
    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::size_t a, b;
        std::cin >> type >> a >> b;
        if (type == 0) {
            sets.unite(a, b);
        } else {
            std::cout << sets.connected(a, b) << '\n';
        }
    }
}
