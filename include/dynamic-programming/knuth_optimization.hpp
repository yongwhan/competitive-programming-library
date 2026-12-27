// SPDX-License-Identifier: MIT
#ifndef CP_KNUTH_OPTIMIZATION_HPP
#define CP_KNUTH_OPTIMIZATION_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <vector>

namespace cp {

// Combine adjacent intervals at cost cost(begin, end), with zero cost for a singleton.
// Requires the Knuth inequalities for rightmost minimizers.
template<class T, class Cost>
T knuth_interval_cost(std::size_t size, Cost cost) {
    if (size < 2) {
        return T{};
    }
    assert(size <= std::numeric_limits<std::size_t>::max() / size);
    std::vector<std::size_t> offsets(size + 1), split_at_end(size + 1);
    for (std::size_t begin = 0; begin < size; ++begin) {
        offsets[begin + 1] = offsets[begin] + size - begin;
    }
    std::vector<T> best(offsets.back());
    for (auto begin = size; begin-- > 0;) {
        split_at_end[begin + 1] = begin + 1;
        for (auto end = begin + 2; end <= size; ++end) {
            const auto lower = split_at_end[end - 1];
            const auto upper = std::min(end - 1, split_at_end[end]);
            assert(begin < lower && lower <= upper && upper < end);
            const auto combine = [&](std::size_t split) {
                return best[offsets[begin] + (split - begin - 1)]
                     + best[offsets[split] + (end - split - 1)];
            };
            auto split = lower;
            T value = combine(lower);
            for (auto mid = lower; mid < upper;) {
                ++mid;
                const T candidate = combine(mid);
                if (!(value < candidate)) {
                    split = mid;
                    value = candidate;
                }
            }
            best[offsets[begin] + (end - begin - 1)] = value + cost(begin, end);
            split_at_end[end] = split;
        }
    }
    return best[size - 1];
}

}  // namespace cp
#endif
