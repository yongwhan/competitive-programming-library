// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/modular_convolution.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t k, n, m;
    if (!(std::cin >> k >> n >> m)) return 0;
    std::vector<std::uint32_t> apples(k + 1), bananas(k + 1);
    for (std::size_t i = 0, weight; i < n; ++i) {
        std::cin >> weight;
        ++apples[weight];
    }
    for (std::size_t i = 0, weight; i < m; ++i) {
        std::cin >> weight;
        ++bananas[weight];
    }
    const auto counts = cp::convolve_bounded_nonnegative(apples, bananas);
    for (std::size_t v = 2; v <= 2 * k; ++v) std::cout << counts[v] << (v == 2 * k ? '\n' : ' ');
}
