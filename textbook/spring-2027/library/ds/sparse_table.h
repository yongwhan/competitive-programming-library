#pragma once
#include <vector>

// Sparse table for idempotent, associative ops (min, max, gcd, AND, OR).
// Build O(n log n), query O(1) on half-open [l, r) with l < r.
template <class T, class Op>
struct SparseTable {
    Op op;
    std::vector<std::vector<T>> t;

    explicit SparseTable(const std::vector<T>& a, Op op_) : op(op_) {
        int n = (int)a.size();
        t.assign(1, a);
        for (int k = 1; (1 << k) <= n; ++k) {
            t.emplace_back(n - (1 << k) + 1);
            for (int i = 0; i + (1 << k) <= n; ++i)
                t[k][i] = op(t[k - 1][i], t[k - 1][i + (1 << (k - 1))]);
        }
    }

    // Fold of a[l..r); requires 0 <= l < r <= n.
    T query(int l, int r) const {
        int k = 31 - __builtin_clz((unsigned)(r - l));
        return op(t[k][l], t[k][r - (1 << k)]);
    }
};
