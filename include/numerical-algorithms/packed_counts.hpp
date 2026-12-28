// SPDX-License-Identifier: MIT
#ifndef CP_PACKED_COUNTS_HPP
#define CP_PACKED_COUNTS_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace cp {

// Count set bits with parallel sums over two-bit, nibble and byte lanes.
inline constexpr unsigned population_count_64(std::uint64_t word) {
    word -= (word >> 1) & 0x5555555555555555ULL;
    word = (word & 0x3333333333333333ULL) + ((word >> 2) & 0x3333333333333333ULL);
    word = (word + (word >> 4)) & 0x0f0f0f0f0f0f0f0fULL;
    return static_cast<unsigned>((word * 0x0101010101010101ULL) >> 56);
}

inline constexpr unsigned population_count_32(std::uint32_t word) {
    word -= (word >> 1) & 0x55555555u;
    word = (word & 0x33333333u) + ((word >> 2) & 0x33333333u);
    word = (word + (word >> 4)) & 0x0f0f0f0fu;
    return (word * 0x01010101u) >> 24;
}

// Compare an array of at least two binary words packed into 32 bits.
inline unsigned minimum_packed_hamming_distance(std::vector<std::uint32_t> words) {
    assert(words.size() >= 2);
    std::sort(words.begin(), words.end());
    if (std::adjacent_find(words.begin(), words.end()) != words.end()) return 0;
    unsigned distance = 32;
    for (std::size_t i = 1; i < words.size(); ++i) {
        const auto word = words[i];
        unsigned local = 32;
        for (std::size_t j = 0; j < i; ++j) {
            local = std::min(local, population_count_32(word ^ words[j]));
        }
        distance = std::min(distance, local);
        if (distance == 1) break;
    }
    return distance;
}

// Count rectangles with all four corners equal to 1 in a rectangular binary grid.
inline std::uint64_t count_one_corner_rectangles(const std::vector<std::string>& grid) {
    if (grid.empty() || grid.front().empty()) return 0;
    const auto words = (grid.front().size() + 63) / 64;
    std::vector<std::uint64_t> bits(grid.size() * words);
    for (std::size_t r = 0; r < grid.size(); ++r) {
        for (std::size_t c = 0; c < grid[r].size(); ++c) {
            if (grid[r][c] == '1') bits[r * words + c / 64] |= std::uint64_t{1} << (c % 64);
        }
    }

    std::uint64_t count = 0;
    for (std::size_t r = 0; r < grid.size(); ++r) {
        const auto* row = bits.data() + r * words;
        for (std::size_t s = 0; s < r; ++s) {
            const auto* other = bits.data() + s * words;
            std::uint64_t shared = 0;
            for (std::size_t w = 0; w < words; ++w) {
                shared += population_count_64(row[w] & other[w]);
            }
            if (shared >= 2) count += shared * (shared - 1) / 2;
        }
    }
    return count;
}

// Return whether each uppercase letter has a rectangle with four matching corners.
inline std::array<bool, 26> same_letter_corner_rectangles(const std::vector<std::string>& grid) {
    std::array<bool, 26> found{};
    if (grid.empty() || grid.front().size() < 2 || grid.size() < 2) return found;
    const auto width = grid.front().size();
    const auto possible_pairs = std::uint64_t{width} * (width - 1) / 2;
    std::array<std::uint64_t, 26> pair_counts{};
    for (const auto& row : grid) {
        std::array<std::uint64_t, 26> frequency{};
        for (const char letter : row) ++frequency[letter - 'A'];
        for (std::size_t c = 0; c < frequency.size(); ++c) {
            if (frequency[c] >= 2) pair_counts[c] += frequency[c] * (frequency[c] - 1) / 2;
        }
    }
    std::uint32_t pending = 0;
    for (std::size_t c = 0; c < found.size(); ++c) {
        found[c] = pair_counts[c] > possible_pairs;
        if (!found[c] && pair_counts[c] >= 2) pending |= std::uint32_t{1} << c;
    }
    if (pending == 0) return found;

    std::vector<std::uint32_t> seen(width * width);
    std::array<std::vector<std::size_t>, 26> columns;
    for (const auto& row : grid) {
        for (auto& uses : columns) uses.clear();
        for (std::size_t i = 0; i < width; ++i) {
            const auto c = row[i] - 'A';
            if ((pending >> c) & 1u) columns[c].push_back(i);
        }
        for (std::size_t c = 0; c < columns.size(); ++c) {
            const auto& uses = columns[c];
            const auto flag = std::uint32_t{1} << c;
            for (std::size_t b = 1; b < uses.size() && !found[c]; ++b) {
                for (std::size_t a = 0; a < b; ++a) {
                    auto& stored = seen[uses[b] * width + uses[a]];
                    if (stored & flag) {
                        found[c] = true;
                        pending &= ~flag;
                        break;
                    }
                    stored |= flag;
                }
            }
        }
        if (pending == 0) break;
    }
    return found;
}

}  // namespace cp
#endif
