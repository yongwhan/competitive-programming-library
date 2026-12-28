// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_FENWICK_TREE_HPP
#define CP_PRINT_FENWICK_TREE_HPP
#include <vector>

namespace cp {
using std::vector;

struct FT {
    vector<long long> bit;
    FT(int n) : bit(n) {}

    void add(int i, long long x) {
        for (; i < int(bit.size()); i |= i + 1) bit[i] += x;
    }

    auto sum(int r) const {
        auto s = 0LL;
        for (; r; r &= r - 1) s += bit[r - 1];
        return s;
    }
};
} // namespace cp
#endif
