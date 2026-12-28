// SPDX-License-Identifier: MIT

#ifndef CP_SUFFIX_ARRAY_HPP
#define CP_SUFFIX_ARRAY_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace cp {

// Lexicographically smallest lowercase string with this suffix order, if one exists.
inline std::optional<std::string> lowercase_string_from_suffix_array(
    const std::vector<std::size_t>& order) {
    const auto n = order.size();
    std::vector<std::size_t> rank(n + 1);
    for (std::size_t i = 0; i < n; ++i) {
        if (order[i] >= n || rank[order[i]] != 0) {
            return std::nullopt;
        }
        rank[order[i]] = i + 1;
    }
    std::string result(n, 'a');
    char symbol = 'a';
    for (std::size_t i = 1; i < n; ++i) {
        if (rank[order[i - 1] + 1] > rank[order[i] + 1]) {
            if (symbol == 'z') {
                return std::nullopt;
            }
            ++symbol;
        }
        result[order[i]] = symbol;
    }
    return result;
}

// Suffix offsets in lexicographic order, comparing unsigned bytes.
inline std::vector<std::size_t> suffix_array(std::string_view text) {
    const std::size_t size = text.size();
    if (size < 2) {
        return std::vector<std::size_t>(size, 0);
    }
    constexpr std::size_t alphabet = std::numeric_limits<unsigned char>::max() + std::size_t{1};
    std::vector<std::size_t> order(size);
    std::vector<std::size_t> rank(size);
    std::vector<std::size_t> shifted(size);
    std::vector<std::size_t> counts(std::max(size, alphabet) + 1);
    std::size_t classes = alphabet;
    for (std::size_t i = 0; i < size; ++i) {
        // Rank zero is reserved for the absent second half.
        rank[i] = static_cast<unsigned char>(text[i]) + std::size_t{1};
        shifted[i] = i;
        ++counts[rank[i]];
    }
    if (counts[rank.front()] == size) {
        // Equal bytes sort by increasing suffix length.
        for (std::size_t i = 0; i < size; ++i) {
            order[i] = size - i - 1;
        }
        return order;
    }
    const auto sort_by_first_rank = [&] {
        std::size_t start = 0;
        for (std::size_t r = 1; r <= classes; ++r) {
            const auto frequency = counts[r];
            counts[r] = start;
            start += frequency;
        }
        for (const auto index : shifted) {
            order[counts[rank[index]]++] = index;
        }
    };
    sort_by_first_rank();
    // Restore byte frequencies for the first doubling round.
    for (std::size_t r = classes; r > 0; --r) {
        counts[r] -= counts[r - 1];
    }

    std::vector<std::size_t> next(size);
    for (std::size_t width = 1; width < size;) {
        // The previous order sorts second halves after shifting their starts left.
        // Offsets whose second half is absent come first.
        std::size_t written = 0;
        for (std::size_t i = size - width; i < size; ++i) {
            shifted[written++] = i;
        }
        for (const auto index : order) {
            if (index >= width) {
                shifted[written++] = index - width;
            }
        }
        sort_by_first_rank();
        const auto second_rank = [&](std::size_t i) {
            return i < size - width ? rank[i + width] : std::size_t{0};
        };
        classes = 1;
        next[order.front()] = classes;
        std::size_t group_start = 0;
        for (std::size_t i = 1; i < size; ++i) {
            const auto previous = order[i - 1];
            const auto current = order[i];
            if (rank[previous] != rank[current] || second_rank(previous) != second_rank(current)) {
                counts[classes++] = i - group_start;
                group_start = i;
            }
            next[current] = classes;
        }
        counts[classes] = size - group_start;
        rank.swap(next);
        if (classes == size || width >= size - width) {
            break;
        }
        width *= 2;
    }
    return order;
}

// Entry i is the common-prefix length of suffixes order[i] and order[i + 1].
inline std::vector<std::size_t> longest_common_prefixes(
    std::string_view text, const std::vector<std::size_t>& order) {
    const auto size = text.size();
    assert(order.size() == size);
    if (size == 0) {
        return {};
    }
    std::vector<std::size_t> rank(size);
    for (std::size_t i = 0; i < size; ++i) {
        assert(order[i] < size);
        rank[order[i]] = i;
    }
    std::vector<std::size_t> result(size - 1);
    std::size_t length = 0;
    for (std::size_t i = 0; i < size; ++i) {
        const auto position = rank[i];
        if (position == size - 1) {
            length = 0;
            continue;
        }
        const auto next = order[position + 1];
        while (length < size - i && length < size - next && text[i + length] == text[next + length]) {
            ++length;
        }
        result[position] = length;
        if (length > 0) {
            --length;
        }
    }
    return result;
}

}  // namespace cp

#endif
