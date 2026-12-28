// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_PALINDROME_RADII_HPP
#define CP_PRINT_PALINDROME_RADII_HPP
#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <string_view>
#include <vector>

namespace cp {
struct PalindromeRadii { std::vector<std::size_t> odd, even; };

inline PalindromeRadii palindrome_radii(std::string_view s) {
    const auto n = s.size();
    PalindromeRadii out{std::vector<std::size_t>(n),std::vector<std::size_t>(n)};
    for (std::size_t even : {0U,1U}) {
        auto& d = even ? out.even : out.odd;
        std::size_t left = 0, right = 0;
        for (std::size_t i = 0; i < n; ++i) {
            auto k = i < right ? std::min(d[left+(right-i)-(1-even)],right-i) : 1-even;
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
