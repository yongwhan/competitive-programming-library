// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SUFFIX_INDEX_HPP
#define CP_PRINT_SUFFIX_INDEX_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstddef>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using std::max;
using std::min;
using std::sort;
using std::pair;
using std::size_t;
using std::string_view;
using std::vector;

inline pair<Indices,Indices> suffix_index(string_view s) {
    auto n = s.size();
    Indices order(n), rank(n+1), next(n+1);
    REP(i,n) {
        order[i] = i;
        rank[i] = 1+static_cast<unsigned char>(s[i]);
    }
    if (n < 2) return {std::move(order),{}};
    for (size_t w = 1;; w *= 2) {
        auto key = [&](auto i) { return pair{rank[i],rank[min(n,i+w)]}; };
        sort(ALL(order),[&](auto i, auto j) { return key(i) < key(j); });
        size_t groups = 0;
        REP(i,n) next[order[i]] = groups += !i || key(order[i-1]) != key(order[i]);
        rank.swap(next);
        if (groups == n) break;
    }
    next.resize(n-1);
    for (size_t i = 0, k = 0; i < n; ++i) {
        auto r = rank[i];
        if (r == n) k = 0;
        else {
            auto j = order[r];
            while (k < n-max(i,j) && s[i+k] == s[j+k]) ++k;
            next[r-1] = k;
            k -= k > 0;
        }
    }
    return {std::move(order),std::move(next)};
}
} // namespace cp
#endif
