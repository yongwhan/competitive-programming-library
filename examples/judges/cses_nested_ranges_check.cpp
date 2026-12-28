// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "sorting-searching/interval_containment.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::pair<std::int64_t, std::int64_t>> ranges(n);
    for (auto& [begin, end] : ranges) std::cin >> begin >> end;
    const auto counts = cp::count_interval_containments(ranges);
    const auto print = [&](const auto& row) {
        for (std::size_t i = 0; i < n; ++i) std::cout << (row[i] != 0) << (i + 1 == n ? '\n' : ' ');
    };
    print(counts.contains);
    print(counts.contained_by);
}
