// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "dynamic-programming/min_plus_convolution.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::int64_t> first(n), second(m);
    for (auto& value : first) std::cin >> value;
    for (auto& value : second) std::cin >> value;

    const auto result = cp::min_plus_convex(first, second);
    for (std::size_t i = 0; i < result.size(); ++i) {
        std::cout << result[i] << (i + 1 == result.size() ? '\n' : ' ');
    }
}
