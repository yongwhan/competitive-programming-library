// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "sorting-searching/ordered_updates.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    constexpr std::uint64_t skipped = 1;
    const auto order = cp::josephus_elimination_order(n, skipped);
    for (std::size_t i = 0; i < n; ++i) std::cout << order[i] << (i + 1 == n ? '\n' : ' ');
}
