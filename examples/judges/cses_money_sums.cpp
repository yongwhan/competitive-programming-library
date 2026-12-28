// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <numeric>
#include <vector>

#include "dynamic-programming/subset_dp.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::size_t> values(n);
    for (auto& value : values) std::cin >> value;
    const auto total = std::accumulate(values.begin(), values.end(), std::size_t{0});
    const auto possible = cp::subset_sum_reachable(total, values);
    const auto count = std::accumulate(possible.begin() + 1, possible.end(), 0);
    std::cout << count << '\n';
    bool first = true;
    for (std::size_t sum = 1; sum <= total; ++sum) {
        if (!possible[sum]) continue;
        if (!first) std::cout << ' ';
        std::cout << sum;
        first = false;
    }
    std::cout << '\n';
}
