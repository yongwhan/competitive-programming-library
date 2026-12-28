// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "data-structures/sliding_window_folds.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, k;
    std::uint32_t seed, a, b, c;
    if (!(std::cin >> n >> k >> seed >> a >> b >> c)) return 0;
    const cp::LinearCongruentialSequence source(seed, a, b, c);
    std::cout << cp::xor_generated_window_minima(n, k, source) << '\n';
}
