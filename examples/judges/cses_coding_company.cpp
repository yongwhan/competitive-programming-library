// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "dynamic-programming/bounded_selection.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, x;
    std::cin >> n >> x;
    std::vector<int> values(n);
    for (auto& value : values) std::cin >> value;
    std::cout << cp::bounded_group_spread_partitions<1'000'000'007>(std::move(values), x) << '\n';
}
