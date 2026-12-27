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
    if (!(std::cin >> n >> m)) {
        return 0;
    }
    std::vector<std::int64_t> convex(n), arbitrary(m);
    for (auto& value : convex) {
        std::cin >> value;
    }
    for (auto& value : arbitrary) {
        std::cin >> value;
    }
    const auto result = cp::min_plus_convex(convex, arbitrary);
    for (std::size_t i = 0; i < result.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << result[i];
    }
    std::cout << '\n';
}
