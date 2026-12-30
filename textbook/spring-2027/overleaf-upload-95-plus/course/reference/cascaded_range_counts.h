#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

class CascadedRangeCounts {
    int n;
    std::vector<std::vector<int>> leftPrefix;
    std::vector<int> keys;

    std::vector<int> build(int p, int l, int r, const std::vector<int>& a) {
        if (r - l == 1) return {a[l]};
        int mid = l + (r - l) / 2;
        const auto left = build(2*p, l, mid, a);
        const auto right = build(2*p+1, mid, r, a);
        std::vector<int> merged;
        merged.reserve(r-l);
        auto& prefix = leftPrefix[p];
        prefix.reserve(r-l+1);
        prefix.push_back(0);
        int i = 0, j = 0;
        const int nl = static_cast<int>(left.size());
        const int nr = static_cast<int>(right.size());
        while (i < nl || j < nr) {
            if (i < nl && (j == nr || left[i] <= right[j]))
                merged.push_back(left[i++]);
            else
                merged.push_back(right[j++]);
            prefix.push_back(i);
        }
        return merged;
    }

    int query(int p, int l, int r, int ql, int qr, int lo, int hi) const {
        if (lo == hi || qr <= l || r <= ql) return 0;
        if (ql <= l && r <= qr) return hi - lo;
        int mid = l + (r - l) / 2;
        const auto& prefix = leftPrefix[p];
        return query(2*p, l, mid, ql, qr, prefix[lo], prefix[hi])
             + query(2*p+1, mid, r, ql, qr, lo-prefix[lo], hi-prefix[hi]);
    }

public:
    // Requires a.size() <= 200000.
    explicit CascadedRangeCounts(const std::vector<int>& a)
        : n(static_cast<int>(a.size())), leftPrefix(4*n) {
        assert(a.size() <= 200000);
        if (n) keys = build(1, 0, n, a);
    }

    // Count positions in [l,r) whose values lie in [low,high).
    int count_between(int l, int r, int low, int high) const {
        assert(0 <= l && l <= r && r <= n);
        if (l == r || low >= high) return 0;
        int lo = std::lower_bound(keys.begin(), keys.end(), low) - keys.begin();
        int hi = std::lower_bound(keys.begin(), keys.end(), high) - keys.begin();
        return query(1, 0, n, l, r, lo, hi);
    }
};
