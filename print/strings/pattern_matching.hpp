// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_PATTERN_MATCHING_HPP
#define CP_PRINT_PATTERN_MATCHING_HPP
#include <cstddef>
#include <numeric>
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
    if (pattern.empty()) {
        matches.resize(text.size()+1);
        std::iota(matches.begin(),matches.end(),size_t{0});
        return matches;
    }
    auto pi = prefix_function(pattern);
    for (size_t i = 0, k = 0; i < text.size(); ++i) {
        while (k && text[i] != pattern[k]) k = pi[k-1];
        k += text[i] == pattern[k];
        if (k == pattern.size()) {
            matches.push_back(i+1-k);
            k = pi[k-1];
        }
    }
    return matches;
}
} // namespace cp
#endif
