// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_PALINDROME_RADII_HPP
#define CP_PRINT_PALINDROME_RADII_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <string_view>
#include <vector>

namespace cp {
using std::min;
using Indices = std::vector<std::size_t>;
using std::size_t;
using std::string_view;
using std::vector;

struct PalindromeRadii { Indices odd, even; };

inline PalindromeRadii palindrome_radii(string_view s) {
    const auto n = s.size();
    PalindromeRadii out{Indices(n),Indices(n)};
    for (size_t even : {0U,1U}) {
        auto& d = even ? out.even : out.odd;
        size_t left = 0, right = 0;
        CP_FOR(i,n) {
            auto k = i < right ? min(d[left+(right-i)-(1-even)],right-i) : 1-even;
            while (k+even <= i && k < n-i && s[i-k-even] == s[i+k]) ++k;
            d[i] = k;
            if (i+k > right) {
                left = i+1-even-k;
                right = i+k;
            }
        }
    }
    return out;
}
} // namespace cp
#endif
