// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SUFFIX_ARRAY_HPP
#define CP_PRINT_SUFFIX_ARRAY_HPP
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <string_view>
#include <vector>

namespace cp {
inline std::vector<std::size_t> suffix_array(std::string_view s) {
    const int n = static_cast<int>(s.size());
    std::vector<int> order(n), rank(n), sorted(n), new_rank(n);
    std::iota(order.begin(),order.end(),0);
    for (int i = 0; i < n; ++i) rank[i] = static_cast<unsigned char>(s[i]);
    std::sort(order.begin(),order.end(),[&](int a, int b) { return rank[a] < rank[b]; });
    int classes = 256;
    for (int w = 1; w < n;) {
        std::vector<int> end(classes);
        for (int r : rank) ++end[r];
        std::partial_sum(end.begin(),end.end(),end.begin());
        // Shift the old order, sorting missing second halves before real ones.
        for (int i = n; i-- > 0;) {
            int p = order[i] - w;
            if (p >= 0) sorted[--end[rank[p]]] = p;
        }
        for (int p = n; p-- > n-w;) sorted[--end[rank[p]]] = p;
        order.swap(sorted);
        auto second = [&](int p) { return p < n-w ? rank[p+w] : -1; };
        classes = 1;
        new_rank[order[0]] = 0;
        for (int i = 1; i < n; ++i) {
            int a = order[i-1], b = order[i];
            classes += rank[a] != rank[b] || second(a) != second(b);
            new_rank[b] = classes - 1;
        }
        rank.swap(new_rank);
        if (classes == n || w >= n-w) break;
        w *= 2;
    }
    return {order.begin(),order.end()};
}

inline std::vector<std::size_t> longest_common_prefixes(
    std::string_view s, const std::vector<std::size_t>& order) {
    auto n = s.size();
    if (!n) return {};
    std::vector<std::size_t> rank(n), lcp(n-1);
    for (std::size_t i = 0; i < n; ++i) rank[order[i]] = i;
    for (std::size_t i = 0, k = 0; i < n; ++i) {
        if (!rank[i]) { k = 0; continue; }
        auto j = order[rank[i]-1];
        while (k < n-i && k < n-j && s[i+k] == s[j+k]) ++k;
        lcp[rank[i]-1] = k;
        if (k) --k;
    }
    return lcp;
}
} // namespace cp
#endif
