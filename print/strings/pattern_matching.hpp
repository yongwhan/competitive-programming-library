// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_PATTERN_MATCHING_HPP
#define CP_PRINT_PATTERN_MATCHING_HPP
#include <cstddef>
#include <string_view>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using std::size_t;
using std::string_view;
using std::vector;

inline Indices prefix_function(string_view s) {
    Indices pi(s.size());
    for (size_t i = 1, k = 0; i < s.size(); ++i) {
        while (k && s[i] != s[k]) k = pi[k-1];
        pi[i] = k += s[i] == s[k];
    }
    return pi;
}

inline Indices kmp_matches(string_view text, string_view pattern) {
    Indices matches;
    auto pi = prefix_function(pattern);
    for (size_t i = 0, k = 0; i <= text.size();) {
        if (k == pattern.size()) {
            matches.push_back(i-k);
            if (k) k = pi[k-1];
            else ++i;
        } else if (i == text.size()) break;
        else if (text[i] == pattern[k]) { ++i; ++k; }
        else if (k) k = pi[k-1];
        else ++i;
    }
    return matches;
}
} // namespace cp
#endif
