// SPDX-License-Identifier: MIT
#ifndef CP_SUFFIX_INDEX_HPP
#define CP_SUFFIX_INDEX_HPP
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using std::max;
using std::pair;
using std::size_t;
using std::string_view;
using std::vector;

inline pair<Indices,Indices> suffix_index(string_view s) {
    auto n = s.size();
    Indices order(n), rank(n), next(n);
    std::iota(order.begin(),order.end(),size_t{0});
    for (size_t i = 0; i < n; ++i) rank[i] = 1+static_cast<unsigned char>(s[i]);
    if (n < 2) return {std::move(order),{}};
    for (size_t w = 1;; w *= 2) {
        auto key = [&](auto i) { return pair{rank[i],i+w < n ? rank[i+w] : 0}; };
        std::sort(order.begin(),order.end(),[&](auto i, auto j) { return key(i) < key(j); });
        size_t groups = 0;
        for (size_t i = 0; i < n; ++i)
            next[order[i]] = groups += i == 0 || key(order[i-1]) != key(order[i]);
        rank.swap(next);
        if (groups == n) break;
    }
    next.resize(n-1);
    for (size_t i = 0, k = 0; i < n; ++i) {
        if (rank[i] == n) { k = 0; continue; }
        auto j = order[rank[i]], bound = n-max(i,j);
        while (k < bound && s[i+k] == s[j+k]) ++k;
        next[rank[i]-1] = k;
        k -= k > 0;
    }
    return {std::move(order),std::move(next)};
}
} // namespace cp
#endif
