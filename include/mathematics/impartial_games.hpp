// SPDX-License-Identifier: MIT
#ifndef CP_IMPARTIAL_GAMES_HPP
#define CP_IMPARTIAL_GAMES_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <vector>

namespace cp {

// At most limit coins can be removed from a single pile per turn (limit > 0).
// Use limit >= every pile size for unrestricted Nim.
inline unsigned nim_value(const std::vector<unsigned>& piles, unsigned limit) {
    assert(limit != 0);
    unsigned value = 0;
    for (const auto pile : piles) value ^= pile <= limit ? pile : pile % (limit + 1);
    return value;
}

// Stones can move from stair i to i-1. Stair 0 has no outgoing move.
inline unsigned stair_game_value(const std::vector<unsigned>& stairs) {
    unsigned value = 0;
    for (std::size_t i = 1; i < stairs.size(); i += 2) value ^= stairs[i];
    return value;
}

// A move decrements any nonempty subset of nonempty piles by one.
inline bool subset_decrement_wins(const std::vector<unsigned>& piles) {
    return std::any_of(piles.begin(), piles.end(), [](unsigned pile) { return pile % 2 != 0; });
}

// A move removes an element of moves (all positive) from one heap.
inline std::vector<bool> subtraction_winners(int maximum, std::vector<int> moves) {
    assert(maximum >= 0);
    std::sort(moves.begin(), moves.end());
    std::vector<bool> wins(static_cast<std::size_t>(maximum) + 1);
    for (int n = 1; n <= maximum; ++n) {
        for (const int move : moves) {
            if (move > n) break;
            if (!wins[n - move]) {
                wins[n] = true;
                break;
            }
        }
    }
    return wins;
}

// Exact Grundy values through maximum for splitting a heap into unequal positive parts.
inline std::vector<int> unequal_split_grundy(int maximum) {
    assert(maximum >= 0);
    const auto size = static_cast<std::size_t>(maximum) + 1;
    std::vector<int> grundy(size);
    std::vector<int> seen(size);
    for (int n = 1; n <= maximum; ++n) {
        for (int left = 1; left < n - left; ++left) {
            const auto value = grundy[left] ^ grundy[n - left];
            if (value <= maximum) seen[value] = n;
        }
        while (seen[grundy[n]] == n) ++grundy[n];
    }
    return grundy;
}

}  // namespace cp
#endif
