// SPDX-License-Identifier: MIT
#ifndef CP_PATTERN_MATCHING_HPP
#define CP_PATTERN_MATCHING_HPP

#include <cstddef>
#include <string_view>
#include <vector>

#include "strings/pattern_occurrences.hpp"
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
    return pattern_occurrences(text, pattern);
}

}  // namespace cp
#endif
