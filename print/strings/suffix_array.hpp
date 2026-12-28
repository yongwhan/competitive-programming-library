// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SUFFIX_ARRAY_HPP
#define CP_PRINT_SUFFIX_ARRAY_HPP
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {
inline std::vector<std::size_t> suffix_array(std::string_view s) {
    const auto n = s.size()+1;
    std::vector<std::size_t> order(n), shifted(n), rank(n), next_rank(n);
    std::iota(order.begin(),order.end(),std::size_t{0});
    for (std::size_t i = 0; i+1 < n; ++i) rank[i] = 1+static_cast<unsigned char>(s[i]);
    std::size_t classes = 257;
    for (std::size_t w = 0;; w = w ? 2*w : 1) {
        std::vector<std::size_t> end(classes);
        for (auto r : rank) ++end[r];
        std::partial_sum(end.begin(),end.end(),end.begin());
        for (auto i = n; i-- > 0;) {
            auto p = order[i]+n-w;
            if (p >= n) p -= n;
            shifted[--end[rank[p]]] = p;
        }
        order.swap(shifted);
        classes = 1;
        next_rank[order[0]] = 0;
        auto key = [&](auto p) { return std::pair{rank[p],rank[(p+w)%n]}; };
        for (std::size_t i = 1; i < n; ++i) {
            classes += key(order[i-1]) != key(order[i]);
            next_rank[order[i]] = classes-1;
        }
        rank.swap(next_rank);
        if (classes == n) return {order.begin()+1,order.end()};
    }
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
