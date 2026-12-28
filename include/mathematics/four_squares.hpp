// SPDX-License-Identifier: MIT
#ifndef CP_FOUR_SQUARES_HPP
#define CP_FOUR_SQUARES_HPP

#include <array>
#include <cassert>
#include <cmath>
#include <vector>

namespace cp {

// Find four nonnegative square roots whose squares sum to n, for n <= 10^7.
class FourSquares {
    std::vector<int> first_square_;

public:
    FourSquares() : first_square_(25'301, -1) {
        for (int c = 0; c * c < static_cast<int>(first_square_.size()); ++c) {
            for (int d = 0; c * c + d * d < static_cast<int>(first_square_.size()); ++d) {
                first_square_[c * c + d * d] = c;
            }
        }
    }

    std::array<int, 4> decompose(int n) const {
        assert(0 <= n && n <= 10'000'000);
        int scale = 1;
        while (n > 0 && n % 4 == 0) {
            n /= 4;
            scale *= 2;
        }
        int a = static_cast<int>(std::sqrt(n));
        // Choose a so that n - a² is never 0, 4 or 7 modulo 8,
        // except for n = 0. Legendre's theorem then gives three squares.
        if (n % 8 == 7) {
            if (a % 2 == 0) --a;
        } else {
            a -= a % 4;
        }
        const auto remainder = n - a * a;
        for (int b = 0; b * b <= remainder; ++b) {
            const auto pair = remainder - b * b;
            const auto c = first_square_[pair];
            if (c == -1) continue;
            const auto d = static_cast<int>(std::sqrt(pair - c * c));
            return {a * scale, b * scale, c * scale, d * scale};
        }
        assert(false);
        return {};
    }
};

}  // namespace cp
#endif
