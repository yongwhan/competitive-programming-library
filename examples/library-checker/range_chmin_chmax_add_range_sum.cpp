// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "data-structures/segment_tree_beats.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, q;
    if (!(std::cin >> n >> q)) {
        return 0;
    }
    std::vector<cp::SegmentTreeBeats::Value> values(n);
    for (auto& value : values) {
        std::cin >> value;
    }
    cp::SegmentTreeBeats tree(values);
    for (std::size_t i = 0; i < q; ++i) {
        int type;
        std::size_t left, right;
        std::cin >> type >> left >> right;
        if (type == 3) {
            std::cout << tree.range_sum(left, right) << '\n';
            continue;
        }
        cp::SegmentTreeBeats::Value value;
        std::cin >> value;
        if (type == 0) {
            tree.range_chmin(left, right, value);
        } else if (type == 1) {
            tree.range_chmax(left, right, value);
        } else {
            tree.range_add(left, right, value);
        }
    }
}
