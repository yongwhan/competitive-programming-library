// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/max_subarray_fold.hpp"
#include "data-structures/segment_tree.hpp"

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
    cp::SegmentTree tree(values, cp::MaxSubarraySummary{}, cp::CombineMaxSubarray{});
    while (q--) {
        std::size_t position;
        std::int64_t value;
        std::cin >> position >> value;
        tree.set(position - 1, cp::MaxSubarraySummary::single(value));
        std::cout << tree.all_fold().best << '\n';
    }
}
