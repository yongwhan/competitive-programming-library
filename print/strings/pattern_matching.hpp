// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_PATTERN_MATCHING_HPP
#define CP_PRINT_PATTERN_MATCHING_HPP
#include <cstddef>
#include <numeric>
#include <string_view>
#include <vector>

namespace cp {
inline std::vector<std::size_t> prefix_function(std::string_view s) {
    std::vector<std::size_t> pi(s.size());
    for (std::size_t i = 1, k = 0; i < s.size(); ++i) {
        while (k && s[i] != s[k]) k = pi[k-1];
        pi[i] = k += s[i] == s[k];
    }
    return pi;
}

inline std::vector<std::size_t> kmp_matches(std::string_view text, std::string_view pattern) {
    std::vector<std::size_t> matches;
    if (pattern.empty()) {
        matches.resize(text.size()+1);
        std::iota(matches.begin(),matches.end(),std::size_t{0});
        return matches;
    }
    auto pi = prefix_function(pattern);
    for (std::size_t i = 0, k = 0; i < text.size(); ++i) {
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
