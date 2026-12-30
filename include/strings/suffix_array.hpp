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

namespace detail {

// Byte ranks often become unique in a few radix-doubling passes. Bound that
// work and hand highly repetitive inputs to induced sorting.
inline std::vector<std::size_t> try_suffix_doubling(std::string_view text) {
    const std::size_t size = text.size();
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
        if (classes == size) {
            return order;
        }
        // Switch early if only a few distinct prefixes represent most
        // suffixes. Cap the doubling work even if classes are more diverse.
        if (width == 32 || (width >= 4 && classes <= 8 * width && classes <= size / 64)) {
            return {};
        }
        width *= 2;
    }
    return order;
}

// The alphabet is dense and the final symbol is a unique zero sentinel.
inline std::vector<std::size_t> induce_suffix_order(
    const std::vector<std::size_t>& symbols, std::size_t alphabet) {
    const auto size = symbols.size();
    if (size == 1) {
        return {0};
    }

    // Type S means this suffix is smaller than the suffix one position later.
    std::vector<unsigned char> ascending(size);
    ascending.back() = true;
    for (std::size_t i = size - 1; i > 0; --i) {
        ascending[i - 1] = symbols[i - 1] < symbols[i]
            || (symbols[i - 1] == symbols[i] && ascending[i]);
    }

    std::vector<std::size_t> leftmost;
    std::vector<std::size_t> name_index(size, size);
    for (std::size_t i = 1; i < size; ++i) {
        if (ascending[i] && !ascending[i - 1]) {
            name_index[i] = leftmost.size();
            leftmost.push_back(i);
        }
    }
    std::vector<std::size_t> boundaries(alphabet + 1);
    for (const auto symbol : symbols) {
        ++boundaries[symbol + 1];
    }
    for (std::size_t i = 1; i < boundaries.size(); ++i) {
        boundaries[i] += boundaries[i - 1];
    }

    std::vector<std::size_t> order(size);
    std::vector<std::size_t> cursor(alphabet);
    const auto induce = [&] {
        std::fill(order.begin(), order.end(), size);
        std::copy(boundaries.begin() + 1, boundaries.end(), cursor.begin());
        for (auto i = leftmost.rbegin(); i != leftmost.rend(); ++i) {
            order[--cursor[symbols[*i]]] = *i;
        }
        std::copy_n(boundaries.begin(), alphabet, cursor.begin());
        for (std::size_t i = 0; i < size; ++i) {
            const auto start = order[i];
            if (start != size && start != 0 && !ascending[start - 1]) {
                order[cursor[symbols[start - 1]]++] = start - 1;
            }
        }
        std::copy(boundaries.begin() + 1, boundaries.end(), cursor.begin());
        for (std::size_t i = size; i > 0; --i) {
            const auto start = order[i - 1];
            if (start != size && start != 0 && ascending[start - 1]) {
                order[--cursor[symbols[start - 1]]] = start - 1;
            }
        }
    };
    induce();
    if (leftmost.size() == 1) {
        return order;
    }

    // Compare each LMS block through the next LMS position, inclusive.
    std::vector<std::size_t> reduced(leftmost.size());
    std::size_t previous = size;
    std::size_t names = 0;
    for (const auto start : order) {
        assert(start < size);
        if (name_index[start] == size) {
            continue;
        }
        bool equal = previous != size;
        for (std::size_t offset = 0; equal; ++offset) {
            const auto a = previous + offset, b = start + offset;
            const bool end_a = offset != 0 && name_index[a] != size;
            const bool end_b = offset != 0 && name_index[b] != size;
            equal = symbols[a] == symbols[b] && ascending[a] == ascending[b] && end_a == end_b;
            if (end_a || end_b) {
                break;
            }
        }
        if (!equal) {
            ++names;
        }
        reduced[name_index[start]] = names - 1;
        previous = start;
    }

    std::vector<std::size_t> sorted_starts(leftmost.size());
    if (names == leftmost.size()) {
        for (std::size_t i = 0; i < leftmost.size(); ++i) {
            sorted_starts[reduced[i]] = leftmost[i];
        }
    } else {
        const auto reduced_order = induce_suffix_order(reduced, names);
        for (std::size_t i = 0; i < leftmost.size(); ++i) {
            sorted_starts[i] = leftmost[reduced_order[i]];
        }
    }
    leftmost.swap(sorted_starts);
    induce();
    return order;
}

}  // namespace detail

// Suffix offsets in lexicographic order, comparing unsigned bytes.
inline std::vector<std::size_t> suffix_array(std::string_view text) {
    if (text.empty()) {
        return {};
    }
    if (text.find_first_not_of(text.front()) == std::string_view::npos) {
        std::vector<std::size_t> order(text.size());
        for (std::size_t i = 0; i < text.size(); ++i) {
            order[i] = text.size() - i - 1;
        }
        return order;
    }
    if (auto order = detail::try_suffix_doubling(text); !order.empty()) {
        return order;
    }
    constexpr std::size_t alphabet = std::numeric_limits<unsigned char>::max() + std::size_t{2};
    std::vector<std::size_t> symbols(text.size() + 1);
    for (std::size_t i = 0; i < text.size(); ++i) {
        symbols[i] = static_cast<unsigned char>(text[i]) + std::size_t{1};
    }
    auto order = detail::induce_suffix_order(symbols, alphabet);
    order.erase(order.begin());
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
