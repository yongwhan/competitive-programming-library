// SPDX-License-Identifier: MIT
#ifndef CP_LETTER_SUBGRID_COUNTS_HPP
#define CP_LETTER_SUBGRID_COUNTS_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>
#include <utility>
#include <vector>

#if defined(__SSE2__)
#include <emmintrin.h>
#endif

#include "data-structures/fenwick_tree.hpp"
#include "numerical-algorithms/packed_counts.hpp"

namespace cp {

using LetterSubgridCounts = std::array<std::uint64_t, 26>;

// The rectangular grid contains uppercase A..Z. Each result is indexed by letter.
inline LetterSubgridCounts monochromatic_filled_squares(const std::vector<std::string>& grid) {
    LetterSubgridCounts total{};
    if (grid.empty()) return total;
    const auto width = grid.front().size();
    std::vector<std::size_t> previous(width + 1), current(width + 1);
    for (std::size_t r = 0; r < grid.size(); ++r) {
        for (std::size_t c = 0; c < width; ++c) {
            const auto ch = grid[r][c];
            auto& side = current[c + 1];
            side = 1;
            if (r != 0 && c != 0 && grid[r - 1][c] == ch &&
                grid[r][c - 1] == ch && grid[r - 1][c - 1] == ch) {
                side += std::min({previous[c], previous[c + 1], current[c]});
            }
            total[ch - 'A'] += side;
        }
        previous.swap(current);
    }
    return total;
}

inline LetterSubgridCounts monochromatic_filled_rectangles(const std::vector<std::string>& grid) {
    LetterSubgridCounts total{};
    if (grid.empty()) return total;
    const auto width = grid.front().size();
    std::vector<std::size_t> heights(width);
    std::vector<std::pair<std::size_t, std::size_t>> minima;
    minima.reserve(width);
    for (std::size_t r = 0; r < grid.size(); ++r) {
        std::uint64_t ending_here = 0;
        minima.clear();
        for (std::size_t c = 0; c < width; ++c) {
            const auto ch = grid[r][c];
            auto& height = heights[c];
            height = r != 0 && grid[r - 1][c] == ch ? height + 1 : 1;
            if (c != 0 && grid[r][c - 1] != ch) {
                minima.clear();
                ending_here = 0;
            }
            std::size_t span = 1;
            while (!minima.empty() && minima.back().first >= height) {
                const auto [old_height, old_span] = minima.back();
                minima.pop_back();
                ending_here -= std::uint64_t{old_height} * old_span;
                span += old_span;
            }
            minima.emplace_back(height, span);
            ending_here += std::uint64_t{height} * span;
            total[ch - 'A'] += ending_here;
        }
    }
    return total;
}

namespace letter_subgrid_detail {

template<std::size_t Lanes>
std::uint64_t all_letter_squares(const std::vector<std::string>& grid, unsigned letters) {
    using Cell = std::array<std::uint16_t, Lanes>;
    const auto width = grid.front().size();
    std::vector<Cell> previous(width + 1), current(width + 1);
    std::uint64_t total = 0;
    for (std::size_t r = 0; r < grid.size(); ++r) {
        for (std::size_t c = 0; c < width; ++c) {
            const auto value = static_cast<unsigned>(grid[r][c] - 'A');
            const auto& up = previous[c + 1];
            const auto& diagonal = previous[c];
            const auto& left = current[c];
            auto& here = current[c + 1];
            std::uint16_t missing = 0;
            for (unsigned k = 0; k < Lanes; ++k) {
                here[k] = k != value && k < letters
                    ? static_cast<std::uint16_t>(1 + std::min(std::min(up[k], diagonal[k]), left[k])) : 0;
                missing = std::max(missing, here[k]);
            }
            total += std::min(r, c) + 1 - missing;
        }
        previous.swap(current);
    }
    return total;
}

#if defined(__SSE2__)
template<std::size_t Blocks>
std::uint64_t all_letter_squares_sse2(const std::vector<std::string>& grid, unsigned letters) {
    struct Cell { __m128i block[Blocks]; };
    const auto width = grid.front().size();
    std::vector<Cell> previous(width + 1), current(width + 1);
    std::array<Cell, 26> keep{};
    for (unsigned value = 0; value < keep.size(); ++value) {
        for (unsigned block = 0; block < Blocks; ++block) {
            alignas(16) std::int16_t lanes[8];
            for (unsigned lane = 0; lane < 8; ++lane) {
                const unsigned letter = 8 * block + lane;
                lanes[lane] = letter < letters && letter != value ? -1 : 0;
            }
            keep[value].block[block] = _mm_load_si128(reinterpret_cast<const __m128i*>(lanes));
        }
    }

    const auto one = _mm_set1_epi16(1);
    std::uint64_t total = 0;
    for (std::size_t r = 0; r < grid.size(); ++r) {
        for (std::size_t c = 0; c < width; ++c) {
            const auto& mask = keep[grid[r][c] - 'A'];
            auto missing = _mm_setzero_si128();
            for (std::size_t block = 0; block < Blocks; ++block) {
                // Each lane is the largest square ending here that omits one letter.
                const auto up = previous[c + 1].block[block];
                const auto diagonal = previous[c].block[block];
                const auto left = current[c].block[block];
                const auto side = _mm_add_epi16(_mm_min_epi16(_mm_min_epi16(up, diagonal), left), one);
                const auto here = _mm_and_si128(side, mask.block[block]);
                current[c + 1].block[block] = here;
                missing = _mm_max_epi16(missing, here);
            }
            missing = _mm_max_epi16(missing, _mm_srli_si128(missing, 8));
            missing = _mm_max_epi16(missing, _mm_srli_si128(missing, 4));
            missing = _mm_max_epi16(missing, _mm_srli_si128(missing, 2));
            total += std::min(r, c) + 1 - _mm_extract_epi16(missing, 0);
        }
        previous.swap(current);
    }
    return total;
}
#endif

inline std::uint32_t letter_bit(char value) {
    return std::uint32_t{1} << (value - 'A');
}

}  // namespace letter_subgrid_detail

// Count squares or rectangles containing all of the first letters uppercase letters.
inline std::uint64_t all_letter_subgrid_squares(const std::vector<std::string>& grid, unsigned letters) {
    assert(1 <= letters && letters <= 26);
    if (grid.empty()) return 0;
    assert(grid.size() <= std::numeric_limits<std::uint16_t>::max() &&
           grid.front().size() <= std::numeric_limits<std::uint16_t>::max());
    const auto full = (std::uint32_t{1} << letters) - 1;
    std::uint32_t seen = 0;
    for (const auto& row : grid) {
        for (char value : row) seen |= letter_subgrid_detail::letter_bit(value);
        if (seen == full) break;
    }
    if (seen != full) return 0;
#if defined(__SSE2__)
    if (std::min(grid.size(), grid.front().size()) <= std::numeric_limits<std::int16_t>::max()) {
        if (letters <= 8) return letter_subgrid_detail::all_letter_squares_sse2<1>(grid, letters);
        if (letters <= 16) return letter_subgrid_detail::all_letter_squares_sse2<2>(grid, letters);
        return letter_subgrid_detail::all_letter_squares_sse2<4>(grid, letters);
    }
#endif
    if (letters <= 4) return letter_subgrid_detail::all_letter_squares<4>(grid, letters);
    if (letters <= 8) return letter_subgrid_detail::all_letter_squares<8>(grid, letters);
    if (letters <= 16) return letter_subgrid_detail::all_letter_squares<16>(grid, letters);
    return letter_subgrid_detail::all_letter_squares<32>(grid, letters);
}

inline std::uint64_t all_letter_subgrid_rectangles(const std::vector<std::string>& grid, unsigned letters) {
    assert(1 <= letters && letters <= 26);
    if (grid.empty()) return 0;
    const auto width = grid.front().size();
    const auto full = (std::uint32_t{1} << letters) - 1;
    std::vector<std::vector<std::uint32_t>> masks(grid.size(), std::vector<std::uint32_t>(width));
    for (std::size_t r = 0; r < grid.size(); ++r) {
        for (std::size_t c = 0; c < width; ++c) masks[r][c] = letter_subgrid_detail::letter_bit(grid[r][c]);
    }
    std::vector<std::uint32_t> column(width);
    std::vector<std::uint32_t> suffix(width + 1);
    std::uint64_t total = 0;
    for (std::size_t top = 0; top < grid.size(); ++top) {
        std::fill(column.begin(), column.end(), 0);
        for (std::size_t bottom = top; bottom < grid.size(); ++bottom) {
            std::size_t start = 0, boundary = 0;
            std::uint32_t tail = 0;
            suffix[0] = 0;
            for (std::size_t end = 0; end < width; ++end) {
                const auto mask = column[end] |= masks[bottom][end];
                if (mask == full) {
                    // Every start up to this column is valid.
                    start = boundary = end + 1;
                    suffix[boundary] = tail = 0;
                } else {
                    tail |= mask;
                    while ((suffix[start] | tail) == full) {
                        if (start == boundary) {
                            // The head is exhausted. Cache suffix ORs of the tail.
                            boundary = end + 1;
                            suffix[boundary] = 0;
                            for (auto i = boundary; i > start; --i) {
                                suffix[i - 1] = suffix[i] | column[i - 1];
                            }
                            tail = 0;
                        }
                        ++start;
                    }
                }
                total += start;
            }
        }
    }
    return total;
}

// A one-row or one-column subgrid has every cell on its border.
inline LetterSubgridCounts monochromatic_border_rectangles(const std::vector<std::string>& grid) {
    LetterSubgridCounts total{};
    if (grid.empty()) return total;
    const auto width = grid.front().size();
    std::vector<std::size_t> up(width);
    for (std::size_t bottom = 0; bottom < grid.size(); ++bottom) {
        const auto& base = grid[bottom];
        for (std::size_t c = 0; c < width; ++c) {
            up[c] = bottom > 0 && grid[bottom - 1][c] == base[c] ? up[c] + 1 : 1;
        }
        for (std::size_t top = 0; top <= bottom; ++top) {
            const auto height = bottom - top + 1;
            const auto& upper = grid[top];
            std::size_t starts = 0;
            char previous = 0;
            for (std::size_t c = 0; c < width; ++c) {
                const char ch = base[c];
                if (ch != previous) starts = 0;
                if (upper[c] != ch) starts = 0;
                else if (up[c] >= height) total[ch - 'A'] += ++starts;
                previous = ch;
            }
        }
    }
    return total;
}

inline LetterSubgridCounts monochromatic_border_squares(const std::vector<std::string>& grid) {
    LetterSubgridCounts result{};
    if (grid.empty() || grid.front().empty()) return result;
    const auto rows = grid.size(), cols = grid.front().size(), limit = std::min(rows, cols);
    assert(limit <= std::numeric_limits<std::uint16_t>::max());
    std::vector<std::uint16_t> before(rows * cols), after(rows * cols);
    std::vector<std::size_t> vertical(cols);
    for (std::size_t row = 0; row < rows; ++row) {
        std::size_t horizontal = 0;
        for (std::size_t col = 0; col < cols; ++col) {
            const auto ch = grid[row][col];
            horizontal = col > 0 && grid[row][col - 1] == ch ? horizontal + 1 : 1;
            vertical[col] = row > 0 && grid[row - 1][col] == ch ? vertical[col] + 1 : 1;
            before[row * cols + col] = static_cast<std::uint16_t>(std::min(horizontal, vertical[col]));
            ++result[ch - 'A'];
        }
    }
    for (std::size_t row = rows; row-- > 0;) {
        std::size_t horizontal = 0;
        for (std::size_t col = cols; col-- > 0;) {
            const auto ch = grid[row][col];
            horizontal = col + 1 < cols && grid[row][col + 1] == ch ? horizontal + 1 : 1;
            vertical[col] = row + 1 < rows && grid[row + 1][col] == ch ? vertical[col] + 1 : 1;
            after[row * cols + col] = static_cast<std::uint16_t>(std::min(horizontal, vertical[col]));
        }
    }
    const auto blocks = (limit + 63) / 64;
    std::vector<std::uint64_t> bits(blocks);
    std::vector<std::size_t> removal(limit, limit), next(limit);
    const auto scan = [&](std::size_t row, std::size_t col) {
        const auto length = std::min(rows - row, cols - col);
        std::fill(removal.begin(), removal.begin() + length, limit);
        std::fill(bits.begin(), bits.end(), 0);
        FenwickTree rank(blocks);
        std::int64_t active = 0;
        for (std::size_t i = 0; i < length; ++i) {
            for (auto j = removal[i]; j != limit; j = next[j]) {
                bits[j / 64] ^= std::uint64_t{1} << (j % 64);
                rank.add(j / 64, -1);
                --active;
            }
            const auto index = (row + i) * cols + col + i;
            // Two feasible corners force the same letter where the runs meet.
            if (before[index] > 1 && active != 0) {
                const auto start = i + 1 - before[index];
                const auto block = start / 64;
                const auto mask = (std::uint64_t{1} << (start % 64)) - 1;
                const auto earlier = rank.prefix_sum(block) + population_count_64(bits[block] & mask);
                result[grid[row + i][col + i] - 'A'] += active - earlier;
            }
            if (after[index] > 1) {
                const auto end = i + after[index];
                if (end < length) {
                    next[i] = removal[end];
                    removal[end] = i;
                }
                bits[i / 64] |= std::uint64_t{1} << (i % 64);
                rank.add(i / 64, 1);
                ++active;
            }
        }
    };
    for (std::size_t row = 0; row < rows; ++row) scan(row, 0);
    for (std::size_t col = 1; col < cols; ++col) scan(0, col);
    return result;
}

}  // namespace cp
#endif
