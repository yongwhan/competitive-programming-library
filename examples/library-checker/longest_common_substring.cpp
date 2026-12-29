// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>

#include "strings/suffix_array.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text, second;
    if (!(std::cin >> text >> second)) return 0;
    const auto separator = text.size();
    text.push_back('\0');  // Neither lowercase input can contain this byte.
    text += second;
    const auto suffixes = cp::suffix_array(text);
    const auto prefixes = cp::longest_common_prefixes(text, suffixes);
    std::size_t first_start = 0, second_start = 0, length = 0;
    for (std::size_t i = 0; i < prefixes.size(); ++i) {
        const auto [left, right] = std::minmax(suffixes[i], suffixes[i + 1]);
        if (left < separator && separator < right && length < prefixes[i]) {
            first_start = left;
            second_start = right - separator - 1;
            length = prefixes[i];
        }
    }
    std::cout << first_start << ' ' << first_start + length << ' '
              << second_start << ' ' << second_start + length << '\n';
}
