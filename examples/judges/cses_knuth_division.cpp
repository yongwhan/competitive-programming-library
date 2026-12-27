// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "dynamic-programming/knuth_optimization.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if (!(std::cin >> n)) {
        return 0;
    }
    std::vector<std::int64_t> prefix(n + 1);
    for (std::size_t i = 0; i < n; ++i) {
        std::int64_t value;
        std::cin >> value;
        prefix[i + 1] = prefix[i] + value;
    }
    const auto answer = cp::knuth_interval_cost<std::int64_t>(n, [&](std::size_t l, std::size_t r) {
        return prefix[r] - prefix[l];
    });
    std::cout << answer << '\n';
}
