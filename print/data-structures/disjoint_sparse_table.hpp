// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_DISJOINT_SPARSE_TABLE_HPP
#define CP_PRINT_DISJOINT_SPARSE_TABLE_HPP
#include <algorithm>
#include <cstddef>
#include <vector>

namespace cp {
using std::min;
// Each level stores suffixes and prefixes on opposite sides of its midpoint.
template<class T, class Op>
class DisjointSparseTable {
    using Index = std::size_t;
    std::vector<T> values;
    std::vector<std::vector<T>> levels;
    std::vector<int> log;
    Op op;

public:
    DisjointSparseTable(const std::vector<T>& values, Op combine)
        : values(values), op(combine) {
        Index n = values.size(), half = 1;
        for (; half < n; half *= 2) {
            auto& row = levels.emplace_back(values);
            for (Index l = 0; l+half < n; l += 2*half) {
                auto m = l+half, r = min(m+half, n);
                for (Index i = m-1; i > l; --i) row[i-1] = op(values[i-1], row[i]);
                for (Index i = m+1; i < r; ++i) row[i] = op(row[i-1], values[i]);
            }
        }
        log.resize(half);
        for (Index i = 2; i < half; ++i) log[i] = log[i/2]+1;
    }
    Index size() const { return values.size(); }
    T fold(Index l, Index r) const {
        --r;
        if (l == r) return values[l];
        const auto& row = levels[log[l ^ r]];
        return op(row[l], row[r]);
    }
};
} // namespace cp
#endif
