// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/wavelet_matrix.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;
    const cp::WaveletMatrix counts(values);

    while (q--) {
        std::size_t a, b;
        std::int64_t low, high;
        std::cin >> a >> b >> low >> high;
        std::cout << counts.count_less(a - 1, b, high + 1) -
                         counts.count_less(a - 1, b, low) << '\n';
    }
}
