// SPDX-License-Identifier: MIT
#ifndef CP_MINIMUM_ROTATION_HPP
#define CP_MINIMUM_ROTATION_HPP

#include <algorithm>
#include <cstddef>
#include <string_view>

namespace cp {

// Earliest offset of the lexicographically smallest cyclic rotation, by unsigned bytes.
// The empty string has offset zero.
inline std::size_t minimum_rotation(std::string_view text) {
    const auto size = text.size();
    if (size < 2) {
        return 0;
    }
    const auto byte = [&](std::size_t start, std::size_t offset) {
        const auto tail = size - start;
        return static_cast<unsigned char>(text[offset < tail ? start + offset : offset - tail]);
    };
    const auto skip = [size](std::size_t start, std::size_t matched, std::size_t other) {
        const auto next = matched < size - start ? start + matched + 1 : size;
        return next == other ? next + 1 : next;
    };
    std::size_t first = 0, second = 1, matched = 0;
    while (first < size && second < size && matched < size) {
        const auto a = byte(first, matched);
        const auto b = byte(second, matched);
        if (a == b) {
            ++matched;
            continue;
        }
        if (a > b) {
            first = skip(first, matched, second);
        } else {
            second = skip(second, matched, first);
        }
        matched = 0;
    }
    return std::min(first, second);
}

}  // namespace cp
#endif
