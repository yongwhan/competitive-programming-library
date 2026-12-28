// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <numeric>
#include <vector>

#include "dynamic-programming/subset_dp.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    const auto total = n * (n + 1) / 2;
    if (total % 2 != 0) {
        std::cout << "0\n";
        return 0;
    }
    // Count the side without n, which uniquely identifies each partition.
    std::vector<std::size_t> values(n - 1);
    std::iota(values.begin(), values.end(), 1);
    std::cout << cp::subset_sum_count<1'000'000'007>(total / 2, values) << '\n';
}
