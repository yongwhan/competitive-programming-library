// SPDX-License-Identifier: MIT
#include <utility>
#include <iostream>
#include <vector>

#include "data-structures/static_range_minimum.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count, queries;
    if (!(std::cin >> count >> queries)) {
        return 0;
    }
    std::vector<int> values(count);
    for (auto& value : values) {
        std::cin >> value;
    }
    const cp::StaticRangeMinimum table(std::move(values));
    for (std::size_t i = 0; i < queries; ++i) {
        std::size_t begin, end;
        std::cin >> begin >> end;
        std::cout << table.minimum(begin, end) << '\n';
    }
}
