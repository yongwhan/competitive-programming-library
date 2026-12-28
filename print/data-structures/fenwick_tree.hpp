// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_FENWICK_TREE_HPP
#define CP_PRINT_FENWICK_TREE_HPP
#include <cstdint>
#include <vector>

namespace cp {
struct FenwickTree {
    using Sum = std::int64_t;
    std::vector<Sum> bit;

    explicit FenwickTree(int n) : bit(n) {}

    void add(int i, Sum delta) {
        for (; i < int(bit.size()); i |= i + 1) bit[i] += delta;
    }

    Sum prefix_sum(int end) const {
        Sum sum = 0;
        for (; end; end &= end - 1) sum += bit[end - 1];
        return sum;
    }

    Sum range_sum(int l, int r) const {
        return prefix_sum(r) - prefix_sum(l);
    }
};
} // namespace cp
#endif
