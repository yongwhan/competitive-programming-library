#pragma once
#include <vector>

// Fenwick tree (binary indexed tree) over [0, n).
// add/sum O(log n); kth order statistic O(log n).
template <class T>
struct Fenwick {
    int n;
    std::vector<T> t;

    explicit Fenwick(int n_) : n(n_), t(n_ + 1, T{}) {}

    // a[i] += v
    void add(int i, T v) {
        for (++i; i <= n; i += i & -i) t[i] += v;
    }

    // sum of a[0..i)
    T sum(int i) const {
        T s{};
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }

    // sum of a[l..r)
    T sum(int l, int r) const { return sum(r) - sum(l); }

    // Requires all a[i] >= 0. Treating a[i] as element counts, returns the
    // 0-based index of the kth smallest element (1-based k), i.e. the
    // smallest i with a[0] + ... + a[i] >= k. Returns n if total < k.
    int kth(T k) const {
        int pos = 0, pw = 1;
        while (2 * pw <= n) pw <<= 1;
        for (; pw; pw >>= 1)
            if (pos + pw <= n && t[pos + pw] < k) {
                pos += pw;
                k -= t[pos];
            }
        return pos;
    }
};
