// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "sorting-searching/ordered_updates.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    std::uint64_t skipped;
    if (!(std::cin >> n >> skipped)) return 0;
    const auto order = cp::josephus_elimination_order(n, skipped);
    for (std::size_t i = 0; i < n; ++i) std::cout << order[i] << (i + 1 == n ? '\n' : ' ');
}
