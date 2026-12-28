// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<std::int64_t> differences(n + 1);
    std::int64_t previous = 0;
    for (std::size_t i = 0; i < n; ++i) {
        std::int64_t value;
        std::cin >> value;
        differences[i] = value - previous;
        previous = value;
    }

    cp::FenwickTree values(differences);
    while (q--) {
        int kind;
        std::size_t a;
        std::cin >> kind >> a;
        if (kind == 1) {
            std::size_t b;
            std::int64_t increment;
            std::cin >> b >> increment;
            values.add(a - 1, increment);
            values.add(b, -increment);
        } else {
            std::cout << values.prefix_sum(a) << '\n';
        }
    }
}
