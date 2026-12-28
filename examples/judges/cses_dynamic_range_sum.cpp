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
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;

    cp::FenwickTree sums(values);
    while (q--) {
        int kind;
        std::size_t a;
        std::cin >> kind >> a;
        if (kind == 1) {
            std::int64_t value;
            std::cin >> value;
            sums.add(a - 1, value - values[a - 1]);
            values[a - 1] = value;
        } else {
            std::size_t b;
            std::cin >> b;
            std::cout << sums.range_sum(a - 1, b) << '\n';
        }
    }
}
