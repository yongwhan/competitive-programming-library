// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "sorting-searching/sum_witnesses.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::int64_t target;
    if (!(std::cin >> n >> target)) return 0;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;
    const auto result = cp::three_sum_indices(values, target);
    if (!result) {
        std::cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (std::size_t i = 0; i < result->size(); ++i) {
        std::cout << (*result)[i] + 1 << (i + 1 == result->size() ? '\n' : ' ');
    }
}
