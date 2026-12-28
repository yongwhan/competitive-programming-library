// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "sorting-searching/sorted_greedy.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;
    std::cout << cp::distinct_value_subsequence_count<1'000'000'007>(std::move(values)) << '\n';
}
