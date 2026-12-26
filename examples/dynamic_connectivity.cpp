// SPDX-License-Identifier: MIT

#include <iostream>

#include "data-structures/disjoint_set.hpp"

int main() {
    cp::DisjointSet cities(4);
    cities.unite(0, 1);
    cities.unite(1, 2);

    std::cout << std::boolalpha;
    std::cout << cities.connected(0, 2) << '\n';
    std::cout << cities.connected(0, 3) << '\n';
}
