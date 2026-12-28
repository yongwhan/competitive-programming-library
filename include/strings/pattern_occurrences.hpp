// SPDX-License-Identifier: MIT
#ifndef CP_PATTERN_OCCURRENCES_HPP
#define CP_PATTERN_OCCURRENCES_HPP
#include <cstddef>
#include <string_view>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using std::size_t;
using std::string_view;

inline Indices pattern_occurrences(string_view text, string_view p) {
    auto n = p.size();
    Indices fail(n), matches;
    size_t k = 0;
    auto read = [&](char c) {
        while (k && (k == n || p[k] != c)) k = fail[k-1];
        k += k < n && p[k] == c;
    };
    for (size_t i = 1; i < n; ++i) {
        read(p[i]);
        fail[i] = k;
    }
    k = 0;
    for (size_t i = 0;; ++i) {
        if (k == n) matches.push_back(i-k);
        if (i == text.size()) return matches;
        read(text[i]);
    }
}

} // namespace cp
#endif
