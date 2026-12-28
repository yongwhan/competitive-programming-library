#pragma once
#include <algorithm>
#include <vector>

// Lazy segment tree: range add, range sum, over long long.
// update/query O(log n). Ranges are half-open [l, r).
struct LazySegmentTree {
    int n;
    std::vector<long long> sum, lz;

    explicit LazySegmentTree(int n_) : n(n_), sum(4 * std::max(n_, 1), 0), lz(4 * std::max(n_, 1), 0) {}

    explicit LazySegmentTree(const std::vector<long long>& a) : LazySegmentTree((int)a.size()) {
        if (n) build(1, 0, n, a);
    }

    // add v to every element of [l, r)
    void update(int l, int r, long long v) {
        if (n) update(1, 0, n, l, r, v);
    }

    // sum of [l, r)
    long long query(int l, int r) { return n ? query(1, 0, n, l, r) : 0; }

  private:
    void build(int x, int lo, int hi, const std::vector<long long>& a) {
        if (hi - lo == 1) { sum[x] = a[lo]; return; }
        int mid = (lo + hi) / 2;
        build(2 * x, lo, mid, a);
        build(2 * x + 1, mid, hi, a);
        sum[x] = sum[2 * x] + sum[2 * x + 1];
    }

    void apply(int x, int lo, int hi, long long v) {
        sum[x] += v * (hi - lo);
        lz[x] += v;
    }

    void push(int x, int lo, int hi) {
        if (lz[x]) {
            int mid = (lo + hi) / 2;
            apply(2 * x, lo, mid, lz[x]);
            apply(2 * x + 1, mid, hi, lz[x]);
            lz[x] = 0;
        }
    }

    void update(int x, int lo, int hi, int l, int r, long long v) {
        if (r <= lo || hi <= l) return;
        if (l <= lo && hi <= r) { apply(x, lo, hi, v); return; }
        push(x, lo, hi);
        int mid = (lo + hi) / 2;
        update(2 * x, lo, mid, l, r, v);
        update(2 * x + 1, mid, hi, l, r, v);
        sum[x] = sum[2 * x] + sum[2 * x + 1];
    }

    long long query(int x, int lo, int hi, int l, int r) {
        if (r <= lo || hi <= l) return 0;
        if (l <= lo && hi <= r) return sum[x];
        push(x, lo, hi);
        int mid = (lo + hi) / 2;
        return query(2 * x, lo, mid, l, r) + query(2 * x + 1, mid, hi, l, r);
    }
};
