// SPDX-License-Identifier: MIT
#ifndef CP_DOMINO_TILINGS_HPP
#define CP_DOMINO_TILINGS_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {

namespace tiling_detail {

inline void complete_column(int width, int row, unsigned occupied, unsigned outgoing,
                            std::vector<unsigned>& results) {
    if (row == width) {
        results.push_back(outgoing);
        return;
    }
    const unsigned bit = 1u << row;
    if (occupied & bit) {
        complete_column(width, row + 1, occupied, outgoing, results);
        return;
    }
    complete_column(width, row + 1, occupied, outgoing | bit, results);
    if (row + 1 < width && !(occupied & (bit << 1))) {
        complete_column(width, row + 2, occupied, outgoing, results);
    }
}

}  // namespace tiling_detail

// Tile an empty rectangle with dominoes. The shorter side must be at most 10.
template<std::uint32_t Mod>
std::uint32_t domino_tiling_count(int rows, int cols) {
    static_assert(Mod > 0);
    const int width = std::min(rows, cols), length = std::max(rows, cols);
    assert(width >= 0 && width <= 10);
    if (width == 0) return 1 % Mod;
    if (width % 2 && length % 2) return 0;
    const auto masks = 1u << width;
    std::vector<std::vector<unsigned>> transitions(masks);
    for (unsigned mask = 0; mask < masks; ++mask) {
        tiling_detail::complete_column(width, 0, mask, 0, transitions[mask]);
    }
    std::vector<std::uint32_t> ways(masks), next(masks);
    ways[0] = 1 % Mod;
    for (int col = 0; col < length; ++col) {
        std::fill(next.begin(), next.end(), 0);
        for (unsigned mask = 0; mask < masks; ++mask) {
            if (ways[mask] == 0) continue;
            for (auto out : transitions[mask]) {
                const auto count = std::uint64_t{next[out]} + ways[mask];
                next[out] = static_cast<std::uint32_t>(count >= Mod ? count - Mod : count);
            }
        }
        ways.swap(next);
    }
    return ways[0];
}

}  // namespace cp
#endif
