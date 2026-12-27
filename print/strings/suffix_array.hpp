// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SUFFIX_ARRAY_HPP
#define CP_PRINT_SUFFIX_ARRAY_HPP
#include <algorithm>
#include <cstddef>
#include <string_view>
#include <vector>

namespace cp {
// Append a zero sentinel, ranking text bytes from 1 through 256.
inline std::vector<std::size_t> suffix_array(std::string_view text) {
    int n = static_cast<int>(text.size()) + 1;
    std::vector<int> order(n), rank(n), shifted(n), next_rank(n);
    std::vector<int> count(std::max(n, 257));
    for (int i = 0; i + 1 < n; ++i) rank[i] = 1 + static_cast<unsigned char>(text[i]);
    auto sort_by_rank = [&](const std::vector<int>& input, int classes) {
        std::fill(count.begin(), count.begin() + classes, 0);
        for (int v : input) ++count[rank[v]];
        for (int i = 1; i < classes; ++i) count[i] += count[i-1];
        for (int i = n; i-- > 0;) order[--count[rank[input[i]]]] = input[i];
    };
    for (int i = 0; i < n; ++i) shifted[i] = i;
    sort_by_rank(shifted, 257);
    int classes = 257;
    for (int width = 1; width < n;) {
        for (int i = 0; i < n; ++i) {
            shifted[i] = order[i] - width;
            if (shifted[i] < 0) shifted[i] += n;
        }
        sort_by_rank(shifted, classes);
        classes = 1;
        next_rank[order[0]] = 0;
        for (int i = 1; i < n; ++i) {
            int a = order[i-1], b = order[i];
            auto second = [&](int v) { return rank[v < n-width ? v+width : v-(n-width)]; };
            if (rank[a] != rank[b] || second(a) != second(b)) ++classes;
            next_rank[b] = classes - 1;
        }
        rank.swap(next_rank);
        if (classes == n || width >= n - width) break;
        width *= 2;
    }
    return {order.begin() + 1, order.end()};
}

inline std::vector<std::size_t> longest_common_prefixes(
    std::string_view text, const std::vector<std::size_t>& order) {
    std::size_t n = text.size(), length = 0;
    if (n == 0) return {};
    std::vector<std::size_t> rank(n), lcp(n - 1);
    for (std::size_t i = 0; i < n; ++i) rank[order[i]] = i;
    for (std::size_t i = 0; i < n; ++i) {
        if (rank[i] == 0) { length = 0; continue; }
        auto j = order[rank[i] - 1];
        while (length < n-i && length < n-j && text[i+length] == text[j+length]) ++length;
        lcp[rank[i] - 1] = length;
        if (length) --length;
    }
    return lcp;
}
} // namespace cp
#endif
