// SPDX-License-Identifier: MIT
#ifndef CP_EDIT_DISTANCE_HPP
#define CP_EDIT_DISTANCE_HPP

#include <algorithm>
#include <cstddef>
#include <numeric>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {

// Levenshtein distance with unit-cost insertion, deletion and substitution.
inline std::size_t edit_distance(std::string_view first, std::string_view second) {
    if (first.size() < second.size()) {
        std::swap(first, second);
    }
    std::vector<std::size_t> row(second.size() + 1);
    std::iota(row.begin(), row.end(), std::size_t{0});
    for (std::size_t i = 0; i < first.size(); ++i) {
        auto diagonal = row[0];
        row[0] = i + 1;
        for (std::size_t j = 0; j < second.size(); ++j) {
            const auto above = row[j + 1];
            row[j + 1] = std::min({above + 1, row[j] + 1, diagonal + (first[i] != second[j])});
            diagonal = above;
        }
    }
    return row.back();
}

}  // namespace cp
#endif
