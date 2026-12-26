// SPDX-License-Identifier: MIT

#ifndef CP_SUFFIX_ARRAY_HPP
#define CP_SUFFIX_ARRAY_HPP

#include <algorithm>
#include <cstddef>
#include <numeric>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {

// Suffix offsets in lexicographic order, comparing unsigned bytes.
inline std::vector<std::size_t> suffix_array(std::string_view text) {
    const std::size_t size = text.size();
    std::vector<std::size_t> order(size);
    std::vector<std::size_t> rank(size);
    std::vector<std::size_t> next(size);
    std::iota(order.begin(), order.end(), std::size_t{0});
    for (std::size_t i = 0; i < size; ++i) {
        rank[i] = static_cast<unsigned char>(text[i]) + 1;
    }
    for (std::size_t width = 1; width < size;) {
        const auto key = [&](std::size_t i) {
            return std::pair{rank[i], width < size - i ? rank[i + width] : std::size_t{0}};
        };
        std::sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
            return key(a) < key(b);
        });
        next[order.front()] = 1;
        for (std::size_t i = 1; i < size; ++i) {
            next[order[i]] = next[order[i - 1]] + (key(order[i - 1]) != key(order[i]));
        }
        rank.swap(next);
        if (rank[order.back()] == size || width >= size - width) {
            break;
        }
        width *= 2;
    }
    return order;
}

}  // namespace cp

#endif
