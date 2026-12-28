// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_ASSIGNMENT_MATCHING_HPP
#define CP_PRINT_ASSIGNMENT_MATCHING_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <utility>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using std::exchange;
using std::pair;
using std::size_t;
using std::swap;
using std::vector;

// Rectangular assignment for at most as many rows as columns.
// Adapted from Jeremy Lim and Joshua Andersson's CC0 WeightedMatching.h in KACTL.
// https://github.com/kth-competitive-programming/kactl/blob/9e037d40fb003cc5cf3d2db6c54c13bca2ff83e4/content/graph/WeightedMatching.h
template<class T>
pair<T,Indices> assignment_matching(const vector<vector<T>>& a) {
    auto n = a.size(), m = n ? a[0].size() : 0;
    vector<T> price(m), dist(m);
    Indices match(n,m), owner(m,n), cols(m), prev(m);
    T total{};
    for (auto i = n; i--;) {
        dist = a[i];
        std::iota(CP_ALL(cols),size_t{0});
        std::fill(CP_ALL(prev),i);
        size_t used = 0, c;
        T delta{};
        for (;;) {
            for (auto j = used; j < m; ++j) {
                auto k = cols[j];
                auto d = dist[k]-price[k];
                if (j == used || d < delta) {
                    delta = d;
                    swap(cols[used],cols[j]);
                }
            }
            c = cols[used++];
            auto r = owner[c];
            if (r == n) break;
            auto base = dist[c]-a[r][c];
            CP_FOR(j,m) {
                auto d = base+a[r][j];
                if (d < dist[j]) { dist[j] = d; prev[j] = r; }
            }
        }
        total += dist[c];
        while (used) {
            auto j = cols[--used];
            price[j] = dist[j]-delta;
        }
        while (c != m) {
            auto r = owner[c] = prev[c];
            c = exchange(match[r],c);
        }
    }
    return {total,std::move(match)};
}
} // namespace cp
#endif
