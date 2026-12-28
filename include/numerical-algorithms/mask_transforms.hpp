// SPDX-License-Identifier: MIT
#ifndef CP_MASK_TRANSFORMS_HPP
#define CP_MASK_TRANSFORMS_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <vector>

namespace cp {

// Count set bits in [0, n]. The result must fit in uint64_t.
inline std::uint64_t prefix_set_bit_count(std::uint64_t n) {
    std::uint64_t count = 0;
    for (std::uint64_t bit = 1; bit <= n;) {
        const auto blocks = n / bit;
        count += (blocks / 2) * bit;
        if (blocks % 2 != 0) count += n % bit + 1;
        if (bit > n / 2) break;
        bit *= 2;
    }
    return count;
}

namespace mask_transform_detail {

// Pair indices that differ in the active bit, skipping implicit zero padding.
template<class T, class Operation>
void transform_pairs(std::vector<T>& values, Operation update) {
    for (std::size_t step = 1; step < values.size(); step *= 2) {
        for (std::size_t high = step; high < values.size(); high += 2 * step) {
            const auto end = std::min(values.size(), high + step);
            for (auto j = high; j < end; ++j) update(values[j - step], values[j]);
        }
    }
}

inline void xor_transform(std::vector<std::int64_t>& values) {
    transform_pairs(values, [](auto& low, auto& high) {
        const auto difference = low - high;
        low += high;
        high = difference;
    });
}

}  // namespace mask_transform_detail

// Replace each entry by the sum over its submasks or supermasks, respectively.
// Unrepresented masks are treated as zero.
template<class T>
void subset_zeta_sum(std::vector<T>& values) {
    mask_transform_detail::transform_pairs(values, [](auto& low, auto& high) { high += low; });
}

template<class T>
void superset_zeta_sum(std::vector<T>& values) {
    mask_transform_detail::transform_pairs(values, [](auto& low, auto& high) { low += high; });
}

template<class T>
void subset_zeta_xor(std::vector<T>& values) {
    mask_transform_detail::transform_pairs(values, [](auto& low, auto& high) { high ^= low; });
}

// Number of nonempty indexed subsets for each exact AND. The frequency
// vector is indexed by mask, with missing higher masks treated as zero.
template<std::uint32_t Mod>
std::vector<std::uint32_t> exact_and_subset_counts(std::vector<std::uint32_t> frequency) {
    static_assert(Mod > 1);
    const auto count = std::accumulate(frequency.begin(), frequency.end(), std::uint64_t{0});
    superset_zeta_sum(frequency);
    std::vector<std::uint32_t> ways(count + 1);
    for (std::size_t i = 1; i < ways.size(); ++i) ways[i] = (2ULL * ways[i - 1] + 1) % Mod;
    for (auto& value : frequency) value = ways[value];
    mask_transform_detail::transform_pairs(frequency, [](auto& low, auto& high) {
        low = low >= high ? low - high : Mod - (high - low);
    });
    return frequency;
}

// Exact ordered-pair counts for xor differences between entries selected from
// a nonnegative histogram. Size must be a power of two and size*sum^2 must
// fit signed 64-bit arithmetic.
inline std::vector<std::int64_t> xor_autocorrelation_counts(std::vector<std::int64_t> frequency) {
    if (frequency.empty()) return frequency;
    const auto size = frequency.size();
    assert((size & (size - 1)) == 0);
    mask_transform_detail::xor_transform(frequency);
    for (auto& value : frequency) value *= value;
    mask_transform_detail::xor_transform(frequency);
    for (auto& value : frequency) value /= static_cast<std::int64_t>(size);
    return frequency;
}

}  // namespace cp
#endif
