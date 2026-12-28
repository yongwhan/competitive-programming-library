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

// Return one longest common subsequence of two vectors of equality-comparable values.
template<class Value>
std::vector<Value> longest_common_subsequence(const std::vector<Value>& first,
                                              const std::vector<Value>& second) {
    const auto width = second.size() + 1;
    std::vector<std::size_t> lengths((first.size() + 1) * width);
    const auto cell = [&](std::size_t i, std::size_t j) -> std::size_t& {
        return lengths[i * width + j];
    };
    for (std::size_t i = 1; i <= first.size(); ++i) {
        for (std::size_t j = 1; j <= second.size(); ++j) {
            cell(i, j) = first[i - 1] == second[j - 1] ? cell(i - 1, j - 1) + 1
                                                      : std::max(cell(i - 1, j), cell(i, j - 1));
        }
    }

    auto i = first.size();
    auto j = second.size();
    std::vector<Value> result;
    result.reserve(cell(i, j));
    while (i > 0 && j > 0) {
        if (first[i - 1] == second[j - 1]) {
            result.push_back(first[i - 1]);
            --i;
            --j;
        } else if (cell(i - 1, j) >= cell(i, j - 1)) {
            --i;
        } else {
            --j;
        }
    }
    std::reverse(result.begin(), result.end());
    return result;
}

}  // namespace cp

#endif
