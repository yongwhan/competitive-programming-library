// SPDX-License-Identifier: MIT
#ifndef CP_XOR_PYRAMID_HPP
#define CP_XOR_PYRAMID_HPP

#include <cassert>
#include <cstddef>
#include <vector>

#include "numerical-algorithms/mask_transforms.hpp"

namespace cp {

// Xor the submask-selected coefficients of the pyramid's apex.
template<class Value>
Value xor_pyramid_peak(const std::vector<Value>& bottom) {
    assert(!bottom.empty());
    const auto levels = bottom.size() - 1;
    Value result{};
    for (auto submask = levels;; submask = (submask - 1) & levels) {
        result ^= bottom[submask];
        if (submask == 0) break;
    }
    return result;
}

// The leftmost entry of each row, from bottom to top.
template<class Value>
std::vector<Value> xor_pyramid_diagonal(std::vector<Value> bottom) {
    subset_zeta_xor(bottom);
    return bottom;
}

// Row numbers run from 1 at the top to n at the bottom.
template<class Value>
std::vector<Value> xor_pyramid_row(std::vector<Value> bottom, std::size_t row) {
    assert(1 <= row && row <= bottom.size());
    auto length = bottom.size();
    auto levels = length - row;
    for (std::size_t jump = 1; levels != 0; levels /= 2, jump *= 2) {
        if ((levels & 1) == 0) continue;
        length -= jump;
        for (std::size_t i = 0; i < length; ++i) bottom[i] ^= bottom[i + jump];
    }
    bottom.resize(row);
    return bottom;
}

}  // namespace cp
#endif
