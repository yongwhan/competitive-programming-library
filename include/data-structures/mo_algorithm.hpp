// SPDX-License-Identifier: MIT
#ifndef CP_MO_ALGORITHM_HPP
#define CP_MO_ALGORITHM_HPP

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <vector>

namespace cp {

struct MoQuery {
    std::size_t begin;
    std::size_t end;
};

// Maintains a half-open window, initially empty, and answers queries by original index.
template <class AddLeft, class AddRight, class RemoveLeft, class RemoveRight, class Answer>
void mo_algorithm(std::size_t array_size, const std::vector<MoQuery>& queries,
                  AddLeft add_left, AddRight add_right, RemoveLeft remove_left,
                  RemoveRight remove_right, Answer answer) {
    if (queries.empty()) {
        return;
    }
    const auto root = static_cast<std::size_t>(std::sqrt(static_cast<long double>(queries.size())));
    const auto block_size = std::max(std::size_t{1}, array_size / root);
    std::vector<std::size_t> order(queries.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
        const auto first = queries[a].begin / block_size;
        const auto second = queries[b].begin / block_size;
        if (first != second) {
            return first < second;
        }
        return first % 2 == 0 ? queries[a].end < queries[b].end : queries[a].end > queries[b].end;
    });

    std::size_t begin = 0, end = 0;
    for (const auto id : order) {
        const auto [left, right] = queries[id];
        assert(left <= right && right <= array_size);
        // Expand before shrinking so every removed element belongs to the current window.
        while (begin > left) {
            add_left(--begin);
        }
        while (end < right) {
            add_right(end++);
        }
        while (begin < left) {
            remove_left(begin++);
        }
        while (end > right) {
            remove_right(--end);
        }
        answer(id);
    }
}

}  // namespace cp
#endif
