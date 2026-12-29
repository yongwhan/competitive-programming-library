// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "data-structures/splay_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> values(n);
    cp::SplayTree<std::pair<int, std::size_t>> positions;
    for (std::size_t i = 0; i < n; ++i) {
        std::cin >> values[i];
        positions.insert({values[i], i});
    }

    for (std::size_t i = 0; i < q; ++i) {
        int type;
        std::size_t left;
        std::cin >> type >> left;
        if (type == 0) {
            int value;
            std::cin >> value;
            if (values[left] != value) {
                positions.erase({values[left], left});
                positions.insert({value, left});
                values[left] = value;
            }
        } else {
            std::size_t right;
            int value;
            std::cin >> right >> value;
            const auto begin = positions.rank({value, left});
            const auto end = positions.rank({value, right});
            std::cout << end - begin << '\n';
        }
    }
}
