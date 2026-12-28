// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "dynamic-programming/divide_conquer_dp.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, schools;
    if (!(std::cin >> n >> schools)) return 0;
    if (schools == n) {
        std::cout << "0\n";
        return 0;
    }
    std::vector<std::int64_t> children(n + 1), positions(n + 1);
    for (std::size_t i = 0; i < n; ++i) {
        std::int64_t count;
        std::cin >> count;
        children[i + 1] = children[i] + count;
        positions[i + 1] = positions[i] + count * static_cast<std::int64_t>(i);
    }

    // Find each weighted median with a cursor that moves only to the right.
    // Nearest-school regions can be contiguous, and their L1 costs are Monge.
    std::vector<std::int64_t> costs(n * n);
    for (std::size_t left = 0; left < n; ++left) {
        auto median = left;
        for (auto right = left; right < n; ++right) {
            const auto weight = children[right + 1] - children[left];
            while (children[median + 1] - children[left] < (weight + 1) / 2) ++median;
            const auto center = static_cast<std::int64_t>(median);
            const auto before = center * (children[median] - children[left]) -
                                (positions[median] - positions[left]);
            const auto after = positions[right + 1] - positions[median] -
                               center * (children[right + 1] - children[median]);
            costs[left * n + right] = before + after;
        }
    }
    const auto answer = cp::monotone_partition_cost<std::int64_t>(
        n, schools, [&](std::size_t l, std::size_t r) { return costs[l * n + r - 1]; });
    std::cout << *answer << '\n';
}
