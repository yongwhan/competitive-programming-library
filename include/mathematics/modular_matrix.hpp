// SPDX-License-Identifier: MIT
#ifndef CP_MODULAR_MATRIX_HPP
#define CP_MODULAR_MATRIX_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

namespace cp {

// Square matrix with entries stored as residues in [0, Mod).
template<std::uint32_t Mod>
class ModularMatrix {
    static_assert(Mod > 0, "matrix modulus must be positive");

public:
    explicit ModularMatrix(std::size_t size) : size_(size) {
        assert(size == 0 || size <= std::numeric_limits<std::size_t>::max() / size);
        cells_.resize(size * size);
    }

    std::size_t size() const { return size_; }

    std::uint32_t& operator()(std::size_t row, std::size_t col) {
        assert(row < size_ && col < size_);
        return cells_[row * size_ + col];
    }

    std::uint32_t operator()(std::size_t row, std::size_t col) const {
        assert(row < size_ && col < size_);
        return cells_[row * size_ + col];
    }

    static ModularMatrix identity(std::size_t size) {
        ModularMatrix result(size);
        for (std::size_t i = 0; i < size; ++i) {
            result(i, i) = 1 % Mod;
        }
        return result;
    }

    ModularMatrix operator*(const ModularMatrix& rhs) const {
        assert(size_ == rhs.size_);
        ModularMatrix result(size_);
        if constexpr (Mod > 1) {
            constexpr std::uint64_t max_residue = Mod - 1;
            constexpr auto terms = (std::numeric_limits<std::uint64_t>::max() - max_residue)
                                   / (max_residue * max_residue);
            std::vector<std::uint64_t> sums(size_);
            for (std::size_t row = 0; row < size_; ++row) {
                std::fill(sums.begin(), sums.end(), std::uint64_t{0});
                for (std::size_t first = 0; first < size_;) {
                    const auto end = first + static_cast<std::size_t>(
                        std::min<std::uint64_t>(size_ - first, terms));
                    for (std::size_t k = first; k < end; ++k) {
                        const auto left = std::uint64_t{(*this)(row, k)};
                        for (std::size_t col = 0; col < size_; ++col) {
                            sums[col] += left * rhs(k, col);
                        }
                    }
                    for (auto& sum : sums) {
                        sum %= Mod;
                    }
                    first = end;
                }
                for (std::size_t col = 0; col < size_; ++col) {
                    result(row, col) = static_cast<std::uint32_t>(sums[col]);
                }
            }
        }
        return result;
    }

    ModularMatrix pow(std::uint64_t exponent) const {
        auto result = identity(size_);
        auto base = *this;
        while (exponent > 0) {
            if (exponent % 2 != 0) {
                result = result * base;
            }
            exponent /= 2;
            if (exponent > 0) {
                base = base * base;
            }
        }
        return result;
    }

private:
    std::size_t size_;
    std::vector<std::uint32_t> cells_;
};

}  // namespace cp
#endif
