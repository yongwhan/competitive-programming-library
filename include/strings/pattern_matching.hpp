// SPDX-License-Identifier: MIT
#ifndef CP_PATTERN_MATCHING_HPP
#define CP_PATTERN_MATCHING_HPP

#include <cstddef>
#include <numeric>
#include <string_view>
#include <vector>

#include "strings/z_function.hpp"

namespace cp {

inline std::vector<std::size_t> prefix_function(std::string_view text) {
    std::vector<std::size_t> prefix(text.size());
    for (std::size_t i = 1; i < text.size(); ++i) {
        auto length = prefix[i - 1];
        while (length > 0 && text[i] != text[length]) {
            length = prefix[length - 1];
        }
        if (text[i] == text[length]) {
            ++length;
        }
        prefix[i] = length;
    }
    return prefix;
}

// Returns all starting offsets, including overlaps. The empty pattern matches every boundary.
inline std::vector<std::size_t> kmp_matches(std::string_view text, std::string_view pattern) {
    if (pattern.empty()) {
        std::vector<std::size_t> matches(text.size() + 1);
        std::iota(matches.begin(), matches.end(), std::size_t{0});
        return matches;
    }
    const auto prefix = prefix_function(pattern);
    std::vector<std::size_t> matches;
    std::size_t length = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        while (length > 0 && text[i] != pattern[length]) {
            length = prefix[length - 1];
        }
        if (text[i] == pattern[length]) {
            ++length;
        }
        if (length == pattern.size()) {
            matches.push_back(i - (length - 1));
            length = prefix[length - 1];
        }
    }
    return matches;
}

}  // namespace cp
#endif
