// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SUFFIX_ARRAY_HPP
#define CP_PRINT_SUFFIX_ARRAY_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using std::pair;
using std::size_t;
using std::string_view;
using std::vector;

inline Indices suffix_array(string_view s) {
    auto n = s.size()+1;
    Indices order(n), shifted(n), rank(n), next(n);
    std::iota(CP_ALL(order),size_t{0});
    CP_FOR(i,n-1) rank[i] = 1+static_cast<unsigned char>(s[i]);
    size_t groups = 257;
    for (size_t w = 0;; w = w ? 2*w : 1) {
        Indices end(groups);
        for (auto r : rank) ++end[r];
        std::partial_sum(CP_ALL(end),end.begin());
        for (auto i = n; i--;) {
            auto p = order[i]+n-w;
            if (p >= n) p -= n;
            shifted[--end[rank[p]]] = p;
        }
        groups = 0;
        auto key = [&](auto p) { return pair{rank[p],rank[(p+w)%n]}; };
        CP_FOR(i,n) {
            if (i && key(shifted[i-1]) != key(shifted[i])) ++groups;
            next[shifted[i]] = groups;
        }
        if (++groups == n) return {shifted.begin()+1,shifted.end()};
        order.swap(shifted);
        rank.swap(next);
    }
}

inline Indices longest_common_prefixes(string_view s, const Indices& order) {
    auto n = s.size();
    if (!n) return {};
    Indices rank(n), lcp(n-1);
    CP_FOR(i,n) rank[order[i]] = i;
    for (size_t i = 0, k = 0; i < n; ++i) {
        auto r = rank[i];
        if (r == 0) { k = 0; continue; }
        auto j = order[r-1];
        auto bound = n-std::max(i,j);
        while (k < bound && s[i+k] == s[j+k]) ++k;
        lcp[r-1] = k;
        k -= k > 0;
    }
    return lcp;
}
} // namespace cp
#endif
