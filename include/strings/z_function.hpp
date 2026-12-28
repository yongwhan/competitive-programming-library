// SPDX-License-Identifier: MIT
#ifndef CP_Z_FUNCTION_HPP
#define CP_Z_FUNCTION_HPP

#include <algorithm>
#include <cstddef>
#include <string_view>
#include <vector>

namespace cp {

// The first element is zero by convention.
inline std::vector<std::size_t> z_function(std::string_view text) {
    std::vector<std::size_t> z(text.size());
    std::size_t left = 0;
    std::size_t right = 0;
    for (std::size_t i = 1; i < text.size(); ++i) {
        if (i < right) {
            z[i] = std::min(right - i, z[i - left]);
        }
        while (z[i] < text.size() - i && text[z[i]] == text[i + z[i]]) {
            ++z[i];
        }
        if (i + z[i] > right) {
            left = i;
            right = i + z[i];
        }
    }
    return z;
}

}  // namespace cp
#endif
