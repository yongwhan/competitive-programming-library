// SPDX-License-Identifier: MIT
#ifndef CP_INVERSE_BURROWS_WHEELER_HPP
#define CP_INVERSE_BURROWS_WHEELER_HPP

#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace cp {

// The last column must contain one sentinel byte, smaller than every other byte.
inline std::optional<std::string> inverse_burrows_wheeler(std::string_view last, char sentinel) {
    constexpr auto alphabet = static_cast<std::size_t>(std::numeric_limits<unsigned char>::max()) + 1;
    std::array<std::size_t, alphabet> starts{};
    const auto marker = static_cast<unsigned char>(sentinel);
    std::size_t start = last.size();
    for (std::size_t i = 0; i < last.size(); ++i) {
        const auto symbol = static_cast<unsigned char>(last[i]);
        if (symbol < marker || (symbol == marker && start != last.size())) {
            return std::nullopt;
        }
        if (symbol == marker) {
            start = i;
        }
        ++starts[symbol];
    }
    if (start == last.size()) {
        return std::nullopt;
    }
    std::size_t prefix = 0;
    for (auto& frequency : starts) {
        const auto count = frequency;
        frequency = prefix;
        prefix += count;
    }
    std::vector<std::size_t> previous(last.size());
    for (std::size_t row = 0; row < last.size(); ++row) {
        previous[row] = starts[static_cast<unsigned char>(last[row])]++;
    }

    std::string result(last.size() - 1, '\0');
    auto row = start;
    for (auto i = result.size(); i-- > 0;) {
        row = previous[row];
        if (row == start) {
            return std::nullopt;
        }
        result[i] = last[row];
    }
    return result;
}

}  // namespace cp

#endif
