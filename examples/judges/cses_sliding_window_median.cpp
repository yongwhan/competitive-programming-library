// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/sliding_window_statistics.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, k;
    if (!(std::cin >> n >> k)) return 0;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;
    const auto answers = cp::sliding_median_costs(values, k);
    for (std::size_t i = 0; i < answers.size(); ++i) {
        std::cout << answers[i].median << (i + 1 == answers.size() ? '\n' : ' ');
    }
}
