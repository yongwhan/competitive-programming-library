// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <string_view>

#include "strings/palindrome_radii.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!(std::cin >> text)) return 0;
    const auto radii = cp::palindrome_radii(text);
    std::size_t best_start = 0, best_length = 1;
    for (std::size_t i = 0; i < text.size(); ++i) {
        const auto odd = radii.odd[i];
        if (2 * odd - 1 > best_length) {
            best_start = i + 1 - odd;
            best_length = 2 * odd - 1;
        }
        const auto even = radii.even[i];
        if (2 * even > best_length) {
            best_start = i - even;
            best_length = 2 * even;
        }
    }
    std::cout << std::string_view(text).substr(best_start, best_length) << '\n';
}
