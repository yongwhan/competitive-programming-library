// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_PATTERN_MATCHING_HPP
#define CP_PRINT_PATTERN_MATCHING_HPP
#include <cstddef>
#include <string_view>
#include <vector>
#include "strings/pattern_occurrences.hpp"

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
    return pattern_occurrences(text,pattern);
}
} // namespace cp
#endif
