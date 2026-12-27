// SPDX-License-Identifier: MIT
#include <algorithm>
#include <iostream>
#include <vector>

#include "data-structures/sparse_table.hpp"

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
    const cp::SparseTable table(values, [](int a, int b) { return std::min(a, b); });
    for (std::size_t i = 0; i < queries; ++i) {
        std::size_t begin, end;
        std::cin >> begin >> end;
        std::cout << table.fold(begin - 1, end) << '\n';
    }
}
