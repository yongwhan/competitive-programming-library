// SPDX-License-Identifier: MIT
#ifndef CP_XOR_SUBARRAYS_HPP
#define CP_XOR_SUBARRAYS_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

#include "numerical-algorithms/mask_transforms.hpp"

namespace cp {
namespace xor_subarray_detail {

inline std::vector<std::uint32_t> prefixes(const std::vector<std::uint32_t>& values) {
    std::vector<std::uint32_t> result(values.size() + 1);
    for (std::size_t i = 0; i < values.size(); ++i) result[i + 1] = result[i] ^ values[i];
    return result;
}

}  // namespace xor_subarray_detail

// Return zero for empty input.
inline std::uint32_t maximum_subarray_xor(const std::vector<std::uint32_t>& values) {
    using Children = std::array<std::uint32_t, 2>;
    std::vector<Children> nodes(1);
    const auto prefixes = xor_subarray_detail::prefixes(values);
    std::uint32_t used_bits = 0;
    for (const auto value : prefixes) used_bits |= value;
    if (used_bits == 0) return 0;
    int top = 31;
    while ((used_bits >> top) == 0) --top;

    const auto insert = [&](std::uint32_t value) {
        std::uint32_t node = 0;
        for (auto bit = top; bit >= 0; --bit) {
            const auto digit = value >> bit & 1u;
            auto child = nodes[node][digit];
            if (child == 0) {
                if (nodes.size() > std::numeric_limits<std::uint32_t>::max()) {
                    throw std::length_error("xor trie exceeds 32-bit indices");
                }
                child = static_cast<std::uint32_t>(nodes.size());
                nodes[node][digit] = child;
                nodes.push_back({});
            }
            node = child;
        }
    };
    insert(0);
    std::uint32_t best = 0;
    for (std::size_t i = 1; i < prefixes.size(); ++i) {
        const auto value = prefixes[i];
        std::uint32_t node = 0, current = 0;
        for (auto bit = top; bit >= 0; --bit) {
            const auto digit = value >> bit & 1u;
            if (nodes[node][digit ^ 1u] != 0) {
                node = nodes[node][digit ^ 1u];
                current |= std::uint32_t{1} << bit;
            } else {
                node = nodes[node][digit];
            }
        }
        best = std::max(best, current);
        insert(value);
    }
    return best;
}

// Enumerate all distinct nonempty subarray xors in increasing order.
inline std::vector<std::uint32_t> distinct_subarray_xors(const std::vector<std::uint32_t>& values) {
    const auto prefixes = xor_subarray_detail::prefixes(values);
    const auto maximum = *std::max_element(prefixes.begin(), prefixes.end());
    const auto max_length = std::vector<std::int64_t>().max_size();
    std::size_t size = 1;
    while (size <= maximum) {
        if (size > max_length / 2) throw std::length_error("xor histogram exceeds vector size");
        size *= 2;
    }
    std::vector<std::int64_t> frequency(size);
    for (auto value : prefixes) ++frequency[value];
    const auto counts = xor_autocorrelation_counts(std::move(frequency));
    std::vector<std::uint32_t> result;
    if (counts[0] > static_cast<std::int64_t>(prefixes.size())) result.push_back(0);
    for (std::size_t i = 1; i < counts.size(); ++i) {
        if (counts[i] > 0) result.push_back(static_cast<std::uint32_t>(i));
    }
    return result;
}

}  // namespace cp
#endif
