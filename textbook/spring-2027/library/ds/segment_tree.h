#pragma once
#include <algorithm>
#include <vector>

// Iterative segment tree: point update, range query on [l, r).
// Op must be associative; `id` must be a two-sided identity for it.
// Non-commutative operations are supported (left/right accumulators
// preserve element order for any n).
// Build O(n), set/query O(log n).
template <class T, class Op>
struct SegmentTree {
    int n;
    T id;
    Op op;
    std::vector<T> t;

    SegmentTree(int n_, T id_, Op op_) : n(n_), id(id_), op(op_), t(2 * std::max(n_, 1), id_) {}

    SegmentTree(const std::vector<T>& a, T id_, Op op_) : SegmentTree((int)a.size(), id_, op_) {
        for (int i = 0; i < n; ++i) t[n + i] = a[i];
        for (int i = n - 1; i >= 1; --i) t[i] = op(t[2 * i], t[2 * i + 1]);
    }

    void set(int i, const T& v) {
        for (t[i += n] = v; i > 1; i >>= 1) t[i >> 1] = op(t[i & ~1], t[i | 1]);
    }

    T get(int i) const { return t[i + n]; }

    // Fold of a[l..r); returns id if l >= r.
    T query(int l, int r) const {
        T resl = id, resr = id;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) resl = op(resl, t[l++]);
            if (r & 1) resr = op(t[--r], resr);
        }
        return op(resl, resr);
    }
};
