// SPDX-License-Identifier: MIT
#ifndef CP_MAX_SUBARRAY_FOLD_HPP
#define CP_MAX_SUBARRAY_FOLD_HPP

#include <algorithm>
#include <cstdint>

namespace cp {

// The empty prefix, suffix and subarray have sum zero.
struct MaxSubarraySummary {
    std::int64_t sum = 0, prefix = 0, suffix = 0, best = 0;

    static MaxSubarraySummary single(std::int64_t value) {
        const auto nonnegative = std::max(std::int64_t{0}, value);
        return {value, nonnegative, nonnegative, nonnegative};
    }
};

struct CombineMaxSubarray {
    MaxSubarraySummary operator()(const MaxSubarraySummary& left,
                                  const MaxSubarraySummary& right) const {
        return {
            left.sum + right.sum,
            std::max(left.prefix, left.sum + right.prefix),
            std::max(right.suffix, right.sum + left.suffix),
            std::max({left.best, right.best, left.suffix + right.prefix}),
        };
    }
};

}  // namespace cp

#endif
