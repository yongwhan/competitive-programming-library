// SPDX-License-Identifier: MIT
#ifndef CP_PALINDROME_RADII_HPP
#define CP_PALINDROME_RADII_HPP

#include <algorithm>
#include <cstddef>
#include <string_view>
#include <vector>

namespace cp {

struct PalindromeRadii {
    std::vector<std::size_t> odd;
    std::vector<std::size_t> even;
};

// Manacher's algorithm. even[i] is centered immediately before i.
inline PalindromeRadii palindrome_radii(std::string_view text) {
    const auto size = text.size();
    PalindromeRadii result{std::vector<std::size_t>(size), std::vector<std::size_t>(size)};
    std::size_t left = 0, right = 0;
    for (std::size_t i = 0; i < size; ++i) {
        auto radius = i < right ? std::min(result.odd[left + (right - 1 - i)], right - i) : 1;
        while (radius <= i && radius < size - i && text[i - radius] == text[i + radius]) {
            ++radius;
        }
        result.odd[i] = radius;
        if (i + radius > right) {
            left = i + 1 - radius;
            right = i + radius;
        }
    }

    left = right = 0;
    for (std::size_t i = 0; i < size; ++i) {
        auto radius = i < right ? std::min(result.even[left + (right - i)], right - i) : 0;
        while (radius < i && radius < size - i && text[i - 1 - radius] == text[i + radius]) {
            ++radius;
        }
        result.even[i] = radius;
        if (i + radius > right) {
            left = i - radius;
            right = i + radius;
        }
    }
    return result;
}

}  // namespace cp
#endif
