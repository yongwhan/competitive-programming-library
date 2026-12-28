// SPDX-License-Identifier: MIT
#ifndef CP_EQUAL_PAIR_REMOVALS_HPP
#define CP_EQUAL_PAIR_REMOVALS_HPP

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

#include "mathematics/modular_combinatorics.hpp"

namespace cp {

// Count histories of deleting adjacent equal-character pairs until the string is empty.
template<std::uint32_t Mod>
std::uint32_t adjacent_pair_removal_count(std::string_view text) {
    using namespace counting_detail;
    const auto n = text.size();
    if (n % 2 != 0) return 0;
    const PrimeBinomial table(Mod, n / 2);
    std::vector<std::vector<std::uint32_t>> ways(n + 1, std::vector<std::uint32_t>(n + 1));
    for (std::size_t i = 0; i <= n; ++i) ways[i][i] = 1;
    for (std::size_t length = 2; length <= n; length += 2) {
        for (std::size_t begin = 0; begin + length <= n; ++begin) {
            const auto end = begin + length;
            for (std::size_t partner = begin + 1; partner < end; partner += 2) {
                if (text[begin] != text[partner]) continue;
                const auto local = multiply<Mod>(ways[begin + 1][partner], ways[partner + 1][end]);
                const auto merge = choose<Mod>(table, length / 2, (end - partner - 1) / 2);
                ways[begin][end] = add<Mod>(ways[begin][end], multiply<Mod>(local, merge));
            }
        }
    }
    return ways[0][n];
}

}  // namespace cp
#endif
