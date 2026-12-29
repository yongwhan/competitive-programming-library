// SPDX-License-Identifier: MIT
#ifndef CP_BINARY_MATRIX_OPERATIONS_HPP
#define CP_BINARY_MATRIX_OPERATIONS_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "mathematics/binary_elimination.hpp"
#include "mathematics/xor_basis.hpp"

namespace cp {

// Multiply packed binary matrices. The inner dimensions must agree.
inline BinaryMatrix binary_product(const BinaryMatrix& left, const BinaryMatrix& right) {
    assert(left.cols() == right.rows());
    BinaryMatrix result(left.rows(), right.cols());
    if (left.rows() == 0 || left.cols() == 0 || right.cols() == 0) return result;

    constexpr std::size_t block = 8, word = 64;
    const auto words = right.cols() / word + (right.cols() % word != 0);
    std::vector<std::uint64_t> packed(right.rows() * words), output(left.rows() * words);
    for (std::size_t i = 0; i < right.rows(); ++i) {
        for (std::size_t j = 0; j < right.cols(); ++j) {
            packed[i * words + j / word] |= std::uint64_t{right.test(i, j)} << (j % word);
        }
    }
    std::vector<std::uint64_t> combinations((std::size_t{1} << block) * words);
    for (std::size_t begin = 0; begin < left.cols(); begin += block) {
        const auto width = std::min(block, left.cols() - begin);
        // Tabulate the xor of every subset of these right-hand rows.
        for (std::size_t bit = 0; bit < width; ++bit) {
            const auto row = packed.begin() + (begin + bit) * words;
            const auto top = std::size_t{1} << bit;
            for (std::size_t mask = 0; mask < top; ++mask) {
                const auto previous = combinations.begin() + mask * words;
                auto next = combinations.begin() + (mask + top) * words;
                for (std::size_t w = 0; w < words; ++w) next[w] = previous[w] ^ row[w];
            }
        }
        for (std::size_t i = 0; i < left.rows(); ++i) {
            std::size_t code = 0;
            for (std::size_t j = 0; j < width; ++j) {
                code |= std::size_t{left.test(i, begin + j)} << j;
            }
            const auto add = combinations.begin() + code * words;
            auto out = output.begin() + i * words;
            for (std::size_t w = 0; w < words; ++w) out[w] ^= add[w];
        }
    }
    for (std::size_t i = 0; i < result.rows(); ++i) {
        for (std::size_t j = 0; j < result.cols(); ++j) {
            if ((output[i * words + j / word] >> (j % word)) & 1U) result.set(i, j);
        }
    }
    return result;
}

// The inputs are independent bases of subspaces of F2^32.
inline std::vector<std::uint32_t> binary_basis_intersection(
    const std::vector<std::uint32_t>& x, const std::vector<std::uint32_t>& y) {
    std::array<std::uint64_t, 32> pivots{};
    for (const auto x_value : x) {
        auto tracked = x_value | (std::uint64_t{x_value} << 32);
        xor_basis_detail::insert_pivot(tracked, pivots);
    }
    std::vector<std::uint32_t> result;
    result.reserve(std::min(x.size(), y.size()));
    for (const auto y_value : y) {
        std::uint64_t tracked = y_value;
        if (!xor_basis_detail::insert_pivot(tracked, pivots)) result.push_back(tracked >> 32);
    }
    return result;
}

}  // namespace cp
#endif
