// SPDX-License-Identifier: MIT
#ifndef CP_PALINDROME_LENGTHS_HPP
#define CP_PALINDROME_LENGTHS_HPP
#include <algorithm>
#include <cstddef>
#include <string_view>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using std::min;
using std::size_t;
using std::string_view;

// Centers alternate between characters and gaps, starting at the first character.
inline Indices palindrome_lengths(string_view s) {
    auto n = 2*s.size()-(s.size() != 0);
    Indices d(n);
    size_t c = 0, end = 0;
    for (size_t i = 0; i < n; ++i) {
        // The right boundary is odd, so the capped length keeps the center's parity.
        auto k = i < end ? min(d[2*c-i],end-i) : 1-i%2;
        while (k < i && i+k+1 < n && s[(i-k-1)/2] == s[(i+k+1)/2]) k += 2;
        d[i] = k;
        if (i+k > end) { c = i; end = i+k; }
    }
    return d;
}
} // namespace cp
#endif
