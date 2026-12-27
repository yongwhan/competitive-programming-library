// SPDX-License-Identifier: MIT
#ifndef CP_MIN_PLUS_CONVOLUTION_HPP
#define CP_MIN_PLUS_CONVOLUTION_HPP

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

#include "dynamic-programming/divide_conquer_dp.hpp"

namespace cp {

// First operand is discrete convex. Evaluate only sums within the valid index ranges.
template<class T>
std::vector<T> min_plus_convex(const std::vector<T>& convex, const std::vector<T>& arbitrary) {
    if (convex.empty() || arbitrary.empty()) {
        return {};
    }
    const auto last_convex = convex.size() - 1;
    const auto last_arbitrary = arbitrary.size() - 1;
    std::vector<T> result(convex.size() + last_arbitrary);
    detail::monotone_minimum_rows(
        result, 0, result.size(), 0, last_arbitrary,
        [&](std::size_t k) {
            return std::pair{k > last_convex ? k - last_convex : std::size_t{0},
                             std::min(k, last_arbitrary)};
        },
        [&](std::size_t k, std::size_t j) { return convex[k - j] + arbitrary[j]; });
    return result;
}

}  // namespace cp
#endif
