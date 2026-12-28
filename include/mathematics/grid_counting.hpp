// SPDX-License-Identifier: MIT
#ifndef CP_GRID_COUNTING_HPP
#define CP_GRID_COUNTING_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "mathematics/modular_combinatorics.hpp"

namespace cp {

template<std::uint32_t Mod>
std::uint32_t nonattacking_bishop_placements(std::size_t side, std::size_t bishops) {
    using namespace counting_detail;
    if (side == 0) return bishops == 0;
    if (bishops > (side == 1 ? 1 : 2 * side - 2)) return 0;
    std::array<std::vector<std::size_t>, 2> lengths;
    for (std::size_t diagonal = 0; diagonal < 2 * side - 1; ++diagonal) {
        lengths[diagonal % 2].push_back(std::min(diagonal + 1, 2 * side - 1 - diagonal));
    }
    std::array<std::vector<std::uint32_t>, 2> placements;
    for (std::size_t color = 0; color < 2; ++color) {
        auto& diagonals = lengths[color];
        auto& ways = placements[color];
        std::sort(diagonals.begin(), diagonals.end());
        ways.assign(bishops + 1, 0);
        ways[0] = 1 % Mod;
        for (auto length : diagonals) {
            for (auto k = std::min(length, bishops) + 1; k-- > 1;) {
                ways[k] = add<Mod>(ways[k], multiply<Mod>(ways[k - 1], length - k + 1));
            }
        }
    }
    std::uint32_t result = 0;
    for (std::size_t black = 0; black <= bishops; ++black) {
        result = add<Mod>(result, multiply<Mod>(placements[0][black], placements[1][bishops - black]));
    }
    return result;
}

// Count right/down walks from (0,0) to (rows-1,cols-1) with sparse zero-based traps.
template<std::uint32_t Mod>
std::uint32_t sparse_grid_path_count(
        std::size_t rows, std::size_t cols, std::vector<std::pair<std::size_t, std::size_t>> traps) {
    using namespace counting_detail;
    if (rows == 0 || cols == 0) return 0;
    const std::pair<std::size_t, std::size_t> start{0, 0}, finish{rows - 1, cols - 1};
    std::sort(traps.begin(), traps.end());
    if (std::binary_search(traps.begin(), traps.end(), start) ||
        std::binary_search(traps.begin(), traps.end(), finish)) return 0;
    traps.erase(std::unique(traps.begin(), traps.end()), traps.end());
    traps.push_back(finish);
    const PrimeBinomial table(Mod, rows + cols - 2);
    std::vector<std::uint32_t> first_hit(traps.size());
    for (std::size_t i = 0; i < traps.size(); ++i) {
        const auto [row, col] = traps[i];
        assert(row < rows && col < cols);
        auto ways = choose<Mod>(table, row + col, row);
        for (std::size_t j = 0; j < i; ++j) {
            const auto [above, left] = traps[j];
            if (above > row || left > col) continue;
            const auto suffix = choose<Mod>(table, row - above + col - left, row - above);
            ways = subtract<Mod>(ways, multiply<Mod>(first_hit[j], suffix));
        }
        first_hit[i] = ways;
    }
    return first_hit.back();
}

// Complete two disjoint permutations marked A and B on a square grid.
template<std::uint32_t Mod>
std::uint32_t two_permutation_grid_completions(const std::vector<std::string>& grid) {
    using namespace counting_detail;
    const auto n = grid.size();
    std::vector<unsigned> rows(n), cols(n);
    std::array<std::vector<std::pair<std::size_t, std::size_t>>, 2> fixed;
    for (std::size_t r = 0; r < n; ++r) {
        for (std::size_t c = 0; c < n; ++c) {
            const char value = grid[r][c];
            if (value == '.') continue;
            const auto color = static_cast<unsigned>(value - 'A');
            assert(color < 2);
            const auto bit = 1u << color;
            if ((rows[r] & bit) != 0 || (cols[c] & bit) != 0) return 0;
            rows[r] |= bit;
            cols[c] |= bit;
            fixed[color].emplace_back(r, c);
        }
    }
    std::array<std::size_t, 2> conflicts{}, free{};
    for (unsigned color = 0; color < 2; ++color) {
        free[color] = n - fixed[color].size();
        const auto bit = 1u << color;
        for (const auto& [r, c] : fixed[1 - color]) {
            if (((rows[r] | cols[c]) & bit) == 0) ++conflicts[color];
        }
    }
    const auto free_rows = static_cast<std::size_t>(std::count(rows.begin(), rows.end(), 0u));
    const auto free_cols = static_cast<std::size_t>(std::count(cols.begin(), cols.end(), 0u));
    const PrimeBinomial table(Mod, n);
    std::uint32_t total = 0;
    for (std::size_t pairs = 0; pairs <= std::min(free_rows, free_cols); ++pairs) {
        auto arrangements = multiply<Mod>(table.factorial(pairs),
            multiply<Mod>(choose<Mod>(table, free_rows, pairs), choose<Mod>(table, free_cols, pairs)));
        for (unsigned color = 0; color < 2; ++color) {
            std::uint32_t ways = 0;
            const auto unassigned = free[color] - pairs;
            for (std::size_t forced = 0; forced <= std::min(unassigned, conflicts[color]); ++forced) {
                add_signed<Mod>(ways, multiply<Mod>(choose<Mod>(table, conflicts[color], forced),
                    table.factorial(unassigned - forced)), forced);
            }
            arrangements = multiply<Mod>(arrangements, ways);
        }
        add_signed<Mod>(total, arrangements, pairs);
    }
    return total;
}

}  // namespace cp
#endif
