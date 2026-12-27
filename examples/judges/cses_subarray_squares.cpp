// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "dynamic-programming/divide_conquer_dp.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, groups;
    if (!(std::cin >> n >> groups)) {
        return 0;
    }
    std::vector<std::int64_t> prefix(n + 1);
    for (std::size_t i = 0; i < n; ++i) {
        std::int64_t value;
        std::cin >> value;
        prefix[i + 1] = prefix[i] + value;
    }
    const auto answer = cp::monotone_partition_cost<std::int64_t>(
        n, groups, [&](std::size_t l, std::size_t r) {
            const auto sum = prefix[r] - prefix[l];
            return sum * sum;
        });
    std::cout << *answer << '\n';
}
