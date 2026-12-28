// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_PALINDROME_RADII_HPP
#define CP_PRINT_PALINDROME_RADII_HPP
#include "../notation.hpp"
#include <cstddef>
#include <string_view>
#include <vector>
#include "strings/palindrome_lengths.hpp"

namespace cp {
using Indices = std::vector<std::size_t>;
using std::string_view;

struct PalindromeRadii { Indices odd, even; };

inline PalindromeRadii palindrome_radii(string_view text) {
    auto lengths = palindrome_lengths(text);
    auto n = text.size();
    PalindromeRadii out{Indices(n),Indices(n)};
    CP_FOR(i,n) {
        out.odd[i] = (lengths[2*i]+1)/2;
        if (i) out.even[i] = lengths[2*i-1]/2;
    }
    return out;
}
} // namespace cp
#endif
