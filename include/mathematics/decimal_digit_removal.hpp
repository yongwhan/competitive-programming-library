// SPDX-License-Identifier: MIT
#ifndef CP_DECIMAL_DIGIT_REMOVAL_HPP
#define CP_DECIMAL_DIGIT_REMOVAL_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>

namespace cp {
namespace decimal_removal_detail {

struct BlockResult {
    std::uint64_t steps = 0;
    unsigned last = 0;
};

class BorrowBlocks {
public:
    // The current suffix has digits-1 nines followed by last. Return the
    // number of subtractions and the final units digit after a prefix borrow.
    BlockResult remove(unsigned digits, unsigned prefix_max, unsigned last) {
        auto& result = memo_[digits][prefix_max][last];
        if (result.steps != 0) return result;
        if (digits == 1) {
            if (last >= prefix_max) result = {2, 10 - prefix_max};
            else result = {1, 10 + last - prefix_max};
        } else {
            result.last = last;
            for (unsigned digit = 10; digit-- > 0;) {
                const auto next = remove(digits - 1, std::max(prefix_max, digit), result.last);
                result.steps += next.steps;
                result.last = next.last;
            }
        }
        return result;
    }

private:
    std::array<std::array<std::array<BlockResult, 10>, 10>, 19> memo_{};
};

}  // namespace decimal_removal_detail

// Minimum steps when subtracting a currently present decimal digit, n <= 10^18.
inline std::uint64_t minimum_digit_subtractions(std::uint64_t n) {
    assert(n <= 1'000'000'000'000'000'000ULL);
    decimal_removal_detail::BorrowBlocks blocks;
    std::uint64_t steps = 0;
    while (n >= 10) {
        auto prefix = n / 10;
        std::uint64_t scale = 10;
        unsigned digits = 1;
        while (prefix >= 10 && prefix % 10 == 9) {
            prefix /= 10;
            scale *= 10;
            ++digits;
        }
        unsigned maximum = 0;
        for (auto scan = prefix; scan != 0; scan /= 10) {
            maximum = std::max(maximum, static_cast<unsigned>(scan % 10));
        }
        const auto result = blocks.remove(digits, maximum, static_cast<unsigned>(n % 10));
        steps += result.steps;
        n = prefix * scale - 10 + result.last;
    }
    return steps + (n != 0);
}

}  // namespace cp
#endif
