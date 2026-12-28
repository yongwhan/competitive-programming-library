// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SPARSE_TABLE_HPP
#define CP_PRINT_SPARSE_TABLE_HPP
#include <algorithm>
#include <vector>

namespace cp {
using std::min;
using std::vector;

template<class T>
struct RMQ {
    vector<vector<T>> t;
    RMQ(const vector<T>& a) : t{a} {
        int n = a.size();
        for (int s = 1; s <= n / 2; s *= 2) {
            t.emplace_back(n - 2*s + 1);
            const auto& b = t[t.size()-2];
            for (int i = 0; i <= n-2*s; ++i)
                t.back()[i] = min(b[i], b[i+s]);
        }
    }

    T get(int l, int r) {
        int k = 31 - __builtin_clz(r-l);
        return min(t[k][l], t[k][r-(1<<k)]);
    }
};
} // namespace cp
#endif
