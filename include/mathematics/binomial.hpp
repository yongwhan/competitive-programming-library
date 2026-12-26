// SPDX-License-Identifier: MIT

#ifndef CP_BINOMIAL_HPP
#define CP_BINOMIAL_HPP

#include <algorithm>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>

namespace cp {

// Exact n choose k, or nullopt if the result exceeds uint64_t.
inline std::optional<std::uint64_t> binomial(std::uint64_t n, std::uint64_t k) {
    if (k > n) {
        return 0;
    }
    k = std::min(k, n - k);
    std::uint64_t answer = 1;
    for (std::uint64_t i = 1; i <= k; ++i) {
        auto numerator = n - k + i;
        const auto common = std::gcd(numerator, i);
        numerator /= common;
        answer /= i / common;
        if (answer > std::numeric_limits<std::uint64_t>::max() / numerator) {
            return std::nullopt;
        }
        answer *= numerator;
    }
    return answer;
}

}  // namespace cp

#endif
