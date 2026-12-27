// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_FENWICK_TREE_HPP
#define CP_PRINT_FENWICK_TREE_HPP
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {
class FenwickTree {
    std::vector<std::int64_t> bit;

public:
    explicit FenwickTree(std::size_t n) : bit(n + 1) {}

    void add(std::size_t i, std::int64_t delta) {
        for (++i; i < bit.size(); i += i & -i) bit[i] += delta;
    }

    std::int64_t prefix_sum(std::size_t end) const {
        std::int64_t sum = 0;
        for (; end; end &= end - 1) sum += bit[end];
        return sum;
    }

    std::int64_t range_sum(std::size_t l, std::size_t r) const {
        return prefix_sum(r) - prefix_sum(l);
    }
};
} // namespace cp
#endif
