// SPDX-License-Identifier: MIT
#ifndef CP_DISTINCT_SUBSEQUENCES_HPP
#define CP_DISTINCT_SUBSEQUENCES_HPP

#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string_view>

namespace cp {

inline std::uint32_t count_distinct_nonempty_subsequences(std::string_view text,
                                                         std::uint32_t modulus) {
    if (modulus == 0) {
        throw std::invalid_argument("subsequence count requires a positive modulus");
    }
    constexpr auto alphabet = static_cast<std::size_t>(std::numeric_limits<unsigned char>::max()) + 1;
    std::array<std::uint64_t, alphabet> previous{};
    std::uint64_t total = 1 % modulus;
    for (const unsigned char symbol : text) {
        const auto next = (2 * total + modulus - previous[symbol]) % modulus;
        previous[symbol] = total;
        total = next;
    }
    return static_cast<std::uint32_t>((total + modulus - 1) % modulus);
}

}  // namespace cp

#endif
