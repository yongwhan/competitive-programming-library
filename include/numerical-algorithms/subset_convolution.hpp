// SPDX-License-Identifier: MIT
#ifndef CP_SUBSET_CONVOLUTION_HPP
#define CP_SUBSET_CONVOLUTION_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace cp {

// Result[mask] sums a[submask] * b[mask ^ submask] over submasks of mask.
template <std::uint32_t Modulus = 998244353>
std::vector<std::uint32_t> subset_convolution(const std::vector<std::uint32_t>& a,
                                              const std::vector<std::uint32_t>& b) {
    static_assert(Modulus >= 2, "subset convolution requires modulus >= 2");
    const auto n = a.size();
    if (n != b.size() || (n != 0 && (n & (n - 1)) != 0)) {
        throw std::invalid_argument("subset convolution requires equal power-of-two lengths");
    }
    if (n == 0) {
        return {};
    }

    std::size_t ranks = 1;
    for (auto length = n; length > 1; length /= 2) {
        ++ranks;
    }
    std::vector<std::uint32_t> left, right;
    if (n > left.max_size() / ranks) {
        throw std::length_error("subset convolution rank table is too large");
    }
    left.resize(n * ranks);
    right.resize(n * ranks);
    std::vector<unsigned char> popcount(n);
    for (std::size_t mask = 0; mask < n; ++mask) {
        popcount[mask] = static_cast<unsigned char>(popcount[mask / 2] + (mask % 2));
        left[mask * ranks + popcount[mask]] = a[mask] % Modulus;
        right[mask * ranks + popcount[mask]] = b[mask] % Modulus;
    }

    const auto add = [](std::uint32_t x, std::uint32_t y) {
        const auto sum = static_cast<std::uint64_t>(x) + y;
        return static_cast<std::uint32_t>(sum >= Modulus ? sum - Modulus : sum);
    };
    const auto subtract = [](std::uint32_t x, std::uint32_t y) {
        return x >= y ? x - y : Modulus - (y - x);
    };
    for (std::size_t bit = 1; bit < n; bit *= 2) {
        for (std::size_t block = 0; block < n; block += 2 * bit) {
            for (auto mask = block; mask < block + bit; ++mask) {
                const auto lo = mask * ranks;
                const auto hi = (mask + bit) * ranks;
                for (std::size_t rank = 0; rank <= popcount[mask]; ++rank) {
                    left[hi + rank] = add(left[hi + rank], left[lo + rank]);
                    right[hi + rank] = add(right[hi + rank], right[lo + rank]);
                }
            }
        }
    }
    for (std::size_t mask = 0; mask < n; ++mask) {
        const auto offset = mask * ranks;
        const std::size_t count = popcount[mask];
        // Descending ranks let the product overwrite the left transform.
        const auto limit = std::min(ranks - 1, 2 * count);
        for (auto rank = limit + 1; rank-- > 0;) {
            std::uint32_t value = 0;
            const auto first = rank > count ? rank - count : 0;
            for (auto i = first; i <= std::min(rank, count); ++i) {
                const auto product = static_cast<std::uint64_t>(left[offset + i]) *
                                     right[offset + rank - i];
                value = add(value, static_cast<std::uint32_t>(product % Modulus));
            }
            left[offset + rank] = value;
        }
    }
    for (std::size_t bit = 1; bit < n; bit *= 2) {
        for (std::size_t block = 0; block < n; block += 2 * bit) {
            for (auto mask = block; mask < block + bit; ++mask) {
                const auto lo = mask * ranks;
                const auto hi = (mask + bit) * ranks;
                // A rank below the destination size cannot contribute to any answer downstream.
                const auto limit = std::min(ranks - 1, 2 * static_cast<std::size_t>(popcount[mask]));
                for (std::size_t rank = popcount[mask + bit]; rank <= limit; ++rank) {
                    left[hi + rank] = subtract(left[hi + rank], left[lo + rank]);
                }
            }
        }
    }

    std::vector<std::uint32_t> result(n);
    for (std::size_t mask = 0; mask < n; ++mask) {
        result[mask] = left[mask * ranks + popcount[mask]];
    }
    return result;
}

}  // namespace cp
#endif
