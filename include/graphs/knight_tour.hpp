// SPDX-License-Identifier: MIT
#ifndef CP_KNIGHT_TOUR_HPP
#define CP_KNIGHT_TOUR_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace cp {

using KnightTour = std::array<std::array<int, 8>, 8>;

// Returns a numbered open tour from the given zero-based row and column.
inline std::optional<KnightTour> knight_tour(std::size_t row, std::size_t column) {
    if (row >= 8 || column >= 8) {
        return std::nullopt;
    }
    constexpr std::array<std::pair<int, int>, 8> offsets{{
        {-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}
    }};
    std::array<std::vector<int>, 64> moves;
    for (int square = 0; square < 64; ++square) {
        for (const auto& [dr, dc] : offsets) {
            const int r = square / 8 + dr, c = square % 8 + dc;
            if (r >= 0 && r < 8 && c >= 0 && c < 8) {
                moves[square].push_back(r * 8 + c);
            }
        }
    }

    KnightTour board{};
    const auto label = [&](int square) -> int& { return board[square / 8][square % 8]; };
    const auto visit = [&](auto&& self, int square, int step) -> bool {
        label(square) = step;
        if (step == 64) {
            return true;
        }
        // Try the destinations that have the fewest onward moves first.
        std::vector<std::pair<int, int>> choices;
        for (const auto to : moves[square]) {
            if (label(to) == 0) {
                const auto degree = std::count_if(
                    moves[to].begin(), moves[to].end(), [&](int next) { return label(next) == 0; });
                choices.emplace_back(static_cast<int>(degree), to);
            }
        }
        std::sort(choices.begin(), choices.end());
        for (const auto& choice : choices) {
            if (self(self, choice.second, step + 1)) {
                return true;
            }
        }
        label(square) = 0;
        return false;
    };
    if (!visit(visit, static_cast<int>(row * 8 + column), 1)) {
        return std::nullopt;
    }
    return board;
}

}  // namespace cp

#endif
