// SPDX-License-Identifier: MIT
#ifndef CP_LONGEST_INCREASING_SUBSEQUENCE_HPP
#define CP_LONGEST_INCREASING_SUBSEQUENCE_HPP

#include <algorithm>
#include <cstddef>
#include <functional>
#include <vector>

namespace cp {

// Returns the indices of one strictly increasing subsequence of maximum length.
template <class Value, class Less = std::less<Value>>
std::vector<std::size_t> longest_increasing_subsequence(const std::vector<Value>& values, Less less = {}) {
    const auto count = values.size();
    std::vector<std::size_t> previous(count, count);
    std::vector<std::size_t> tails;
    for (std::size_t i = 0; i < count; ++i) {
        const auto it = std::lower_bound(tails.begin(), tails.end(), values[i],
                                         [&](std::size_t index, const Value& value) {
                                             return less(values[index], value);
                                         });
        if (it != tails.begin()) {
            previous[i] = *(it - 1);
        }
        if (it == tails.end()) {
            tails.push_back(i);
        } else {
            *it = i;
        }
    }
    std::vector<std::size_t> result(tails.size());
    if (!tails.empty()) {
        auto index = tails.back();
        for (auto slot = result.rbegin(); slot != result.rend(); ++slot) {
            *slot = index;
            index = previous[index];
        }
    }
    return result;
}

}  // namespace cp
#endif
