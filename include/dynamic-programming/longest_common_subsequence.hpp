// SPDX-License-Identifier: MIT

#ifndef CP_LONGEST_COMMON_SUBSEQUENCE_HPP
#define CP_LONGEST_COMMON_SUBSEQUENCE_HPP

#include <algorithm>
#include <cstddef>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {

inline std::size_t lcs_length(std::string_view first, std::string_view second) {
    if (second.size() > first.size()) {
        std::swap(first, second);
    }
    std::vector<std::size_t> lengths(second.size() + 1);
    for (char candidate : first) {
        std::size_t diagonal = 0;
        for (std::size_t j = 0; j < second.size(); ++j) {
            const auto above = lengths[j + 1];
            lengths[j + 1] = candidate == second[j] ? diagonal + 1 : std::max(above, lengths[j]);
            diagonal = above;
        }
    }
    return lengths.back();
}

}  // namespace cp

#endif
