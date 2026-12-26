// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <vector>

#include "data-structures/disjoint_sparse_table.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t length, queries;
    if (!(std::cin >> length >> queries)) {
        return 0;
    }
    std::vector<std::uint64_t> values(length);
    for (auto& value : values) {
        std::cin >> value;
    }
    const cp::DisjointSparseTable table(values, std::plus<>{});
    for (std::size_t i = 0; i < queries; ++i) {
        std::size_t begin, end;
        std::cin >> begin >> end;
        std::cout << table.fold(begin, end) << '\n';
    }
}
