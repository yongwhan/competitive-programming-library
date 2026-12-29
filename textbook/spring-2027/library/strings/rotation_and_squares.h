#pragma once
#include "zfunc.h"

#include <string_view>

namespace cplib {

// Smallest start attaining the least rotation, in unsigned byte order.
inline int least_rotation_index(std::string_view text) {
    int n = static_cast<int>(text.size());
    if (n == 0) return 0;
    int first = 0, second = 1, same = 0;
    auto byte = [&](int position) {
        return static_cast<unsigned char>(text[position % n]);
    };

    while (first < n && second < n && same < n) {
        auto x = byte(first + same), y = byte(second + same);
        if (x == y) {
            ++same;
        } else {
            int& loser = x > y ? first : second;
            loser += same + 1;
            if (first == second) ++loser;
            same = 0;
        }
    }
    return std::min(first, second);
}

namespace detail {

// Input contains lowercase letters. Call emit(first, last, period)
// for every disjoint group of square occurrences. Starts are inclusive.
template<class Emit>
void square_groups(std::string_view text, int offset, Emit& emit) {
    int n = static_cast<int>(text.size());
    if (n < 2) return;
    int m = n / 2, r = n - m;
    auto left = text.substr(0, m);
    auto right = text.substr(m);
    {
        std::string reversedLeft(left.rbegin(), left.rend());
        std::string reversedRight(right.rbegin(), right.rend());
        auto zLeft = z_function(reversedLeft);
        auto zRight = z_function(std::string(right));
        auto forward = z_function(std::string(right) + '#' + std::string(left));
        auto backward = z_function(reversedLeft + '#' + reversedRight);

        auto report = [&](int p, int anchor, int back, int ahead,
                          int caseFirst, int caseLast) {
            if (ahead == 0) return;
            int first = std::max({0, anchor - back, caseFirst});
            int last = std::min({n - 2 * p, anchor + ahead - p, caseLast});
            if (first <= last) emit(offset + first, offset + last, p);
        };

        for (int p = 1; p <= m; ++p) {
            // The split lies in the second copy or at its start.
            int x = m - p;
            int back = p < m ? zLeft[p] : 0;
            report(p, x, back, forward[r + 1 + x], m - 2 * p + 1, m - p);

            // The split lies strictly inside the first copy.
            if (p < r) {
                report(p, m, backward[m + 1 + r - p], zRight[p],
                       m - p + 1, m - 1);
            }
        }
    }

    square_groups(left, offset, emit);
    square_groups(right, offset + m, emit);
}

}  // namespace detail

template<class Emit>
void square_groups(std::string_view text, Emit emit) {
    detail::square_groups(text, 0, emit);
}

}  // namespace cplib
