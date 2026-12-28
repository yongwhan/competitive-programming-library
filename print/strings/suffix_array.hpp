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
using std::exchange;
using std::max;
using std::pair;
using std::size_t;
using std::string_view;
using std::vector;

inline Indices suffix_array(string_view s) {
    auto n = s.size();
    Indices order(n), rank(n), next(n), start(max(n,size_t{256}));
    std::iota(CP_ALL(order),size_t{0});
    CP_FOR(i,n) ++start[rank[i] = static_cast<unsigned char>(s[i])];
    size_t count = 0;
    for (auto& x : start) count += exchange(x,count);
    for (size_t w = 0;; w = w ? 2*w : 1) {
        // Suffixes with no second half sort before the already ranked tails.
        auto put = [&](auto i) { next[start[rank[i]]++] = i; };
        for (auto i = n-w; i < n; ++i) put(i);
        for (auto i : order) if (i >= w) put(i-w);
        auto key = [&](auto i) { return pair{rank[i],i+w < n ? rank[i+w]+1 : 0}; };
        size_t left = 0, groups = 0;
        CP_FOR(i,n) {
            if (!i || key(next[i-1]) != key(next[i])) {
                start[i] = left = i;
                ++groups;
            }
            order[next[i]] = left;
        }
        if (groups == n) return next;
        rank.swap(order);
        order.swap(next);
    }
}

inline Indices longest_common_prefixes(string_view s, const Indices& order) {
    auto n = s.size();
    Indices rank(n), lcp(n-(n != 0));
    CP_FOR(i,n) rank[order[i]] = i;
    for (size_t i = 0, k = 0; i < n; ++i) {
        if (auto r = rank[i]; r+1 < n) {
            auto j = order[r+1], bound = n-max(i,j);
            while (k < bound && s[i+k] == s[j+k]) ++k;
            lcp[r] = k;
            k -= k > 0;
        } else k = 0;
    }
    return lcp;
}
} // namespace cp
#endif
