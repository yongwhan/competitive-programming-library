// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/multipoint_evaluation.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, count;
    std::uint32_t first, ratio;
    if (!(std::cin >> n >> count >> first >> ratio)) return 0;
    std::vector<std::uint32_t> input(n);
    for (auto& value : input) std::cin >> value;
    const auto result = cp::multipoint_evaluation_geometric(input, first, ratio, count);
    for (std::size_t i = 0; i < result.size(); ++i) {
        if (i != 0) std::cout << ' ';
        std::cout << result[i];
    }
    std::cout << '\n';
}
