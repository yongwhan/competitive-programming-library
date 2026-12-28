// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/disjoint_sparse_table.hpp"
#include "data-structures/max_subarray_fold.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<cp::MaxSubarraySummary> values(n);
    for (auto& entry : values) {
        std::int64_t value;
        std::cin >> value;
        entry = cp::MaxSubarraySummary::single(value);
    }
    const cp::DisjointSparseTable table(values, cp::CombineMaxSubarray{});
    while (q--) {
        std::size_t a, b;
        std::cin >> a >> b;
        std::cout << table.fold(a - 1, b).best << '\n';
    }
}
