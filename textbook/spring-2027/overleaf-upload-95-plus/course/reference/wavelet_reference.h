#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

class WaveletMatrix {
    struct Level {
        std::vector<int> zeros;
        int split;
    };
    std::vector<int> values;
    std::vector<Level> levels;

public:
    explicit WaveletMatrix(const std::vector<int>& a) : values(a) {
        std::sort(values.begin(), values.end());
        values.erase(std::unique(values.begin(), values.end()), values.end());
        int n = int(a.size());
        std::vector<int> ranks(n), next(n);
        for (int i = 0; i < n; ++i)
            ranks[i] = int(std::lower_bound(values.begin(), values.end(), a[i])
                           - values.begin());
        int bits = 0;
        for (int x = int(values.size()) - 1; x > 0; x >>= 1) ++bits;
        for (int bit = bits - 1; bit >= 0; --bit) {
            std::vector<int> zeros(n+1);
            for (int i = 0; i < n; ++i)
                zeros[i+1] = zeros[i] + ((ranks[i] >> bit & 1) == 0);
            int split = zeros.back();
            int low = 0, high = split;
            for (int rank : ranks) {
                if (rank >> bit & 1) next[high++] = rank;
                else next[low++] = rank;
            }
            levels.push_back({std::move(zeros), split});
            ranks.swap(next);
        }
    }

    // Half-open positions, zero-based order statistic.
    int kth(int l, int r, int k) const {
        assert(0 <= k && k < r-l);
        int rank = 0;
        for (const Level& level : levels) {
            int a = level.zeros[l], b = level.zeros[r];
            rank <<= 1;
            if (k < b-a) {
                l = a; r = b;
            } else {
                k -= b-a;
                rank |= 1;
                l = level.split + (l - a);
                r = level.split + (r - b);
            }
        }
        return values[rank];
    }

    int count_less(int l, int r, int value) const {
        int threshold = int(std::lower_bound(values.begin(), values.end(), value)
                            - values.begin());
        if (threshold == int(values.size())) return r-l;
        int bit = int(levels.size()) - 1;
        int count = 0;
        for (const Level& level : levels) {
            int a = level.zeros[l], b = level.zeros[r];
            if (threshold >> bit & 1) {
                count += b-a;
                l = level.split + (l - a);
                r = level.split + (r - b);
            } else {
                l = a; r = b;
            }
            --bit;
        }
        return count;
    }

    int count_between(int l, int r, int low, int high) const {
        return low < high ? count_less(l,r,high) - count_less(l,r,low) : 0;
    }
};
