// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <limits>
#include <vector>

#include "data-structures/segment_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> values(n);
    for (auto& value : values) std::cin >> value;
    cp::SegmentTree minima(values, std::numeric_limits<int>::max(),
                           [](int a, int b) { return std::min(a, b); });
    while (q--) {
        int kind;
        std::size_t a;
        std::cin >> kind >> a;
        if (kind == 1) {
            int value;
            std::cin >> value;
            minima.set(a - 1, value);
        } else {
            std::size_t b;
            std::cin >> b;
            std::cout << minima.fold(a - 1, b) << '\n';
        }
    }
}
