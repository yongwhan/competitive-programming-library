// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>

#include "strings/palindrome_radii.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string text;
    if (!(std::cin >> text)) {
        return 0;
    }
    const auto radii = cp::palindrome_radii(text);
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (i != 0) {
            std::cout << ' ' << 2 * radii.even[i] << ' ';
        }
        std::cout << 2 * radii.odd[i] - 1;
    }
    std::cout << '\n';
}
