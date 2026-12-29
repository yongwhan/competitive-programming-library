// SPDX-License-Identifier: MIT
#ifndef CP_DISTINCT_SUBSEQUENCES_HPP
#define CP_DISTINCT_SUBSEQUENCES_HPP

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace cp {

namespace detail {

template<class Previous, class Index>
std::uint32_t count_indexed_subsequences(std::size_t count, Previous& previous, Index index_at, std::uint32_t modulus) {
    std::uint64_t total = 1 % modulus;
    for (std::size_t i = 0; i < count; ++i) {
        const auto symbol = index_at(i);
        assert(symbol < previous.size());
        const auto next = (2 * total + modulus - previous[symbol]) % modulus;
        previous[symbol] = total;
        total = next;
    }
    return static_cast<std::uint32_t>((total + modulus - 1) % modulus);
}

}  // namespace detail

inline std::uint32_t count_distinct_nonempty_subsequences(std::string_view text,
                                                         std::uint32_t modulus) {
    if (modulus == 0) {
        throw std::invalid_argument("subsequence count requires a positive modulus");
    }
    constexpr auto alphabet = static_cast<std::size_t>(std::numeric_limits<unsigned char>::max()) + 1;
    std::array<std::uint64_t, alphabet> previous{};
    return detail::count_indexed_subsequences(text.size(), previous,
        [&text](std::size_t i) { return static_cast<unsigned char>(text[i]); }, modulus);
}

// Symbols must be zero-based IDs smaller than alphabet_size.
inline std::uint32_t count_distinct_nonempty_subsequences(const std::vector<std::size_t>& symbols,
                                                         std::size_t alphabet_size, std::uint32_t modulus) {
    if (modulus == 0) {
        throw std::invalid_argument("subsequence count requires a positive modulus");
    }
    std::vector<std::uint64_t> previous(alphabet_size);
    return detail::count_indexed_subsequences(symbols.size(), previous,
        [&symbols](std::size_t i) { return symbols[i]; }, modulus);
}

}  // namespace cp

#endif
