// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "sorting-searching/subarray_search.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::size_t shortest, longest;
    if (!(std::cin >> n >> shortest >> longest)) return 0;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;
    std::cout << cp::maximum_bounded_subarray_sum(values, shortest, longest) << '\n';
}
