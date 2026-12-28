// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>

#include "strings/palindrome_lengths.hpp"
#include "strings/palindrome_radii.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string text;
    if (!(std::cin >> text)) {
        return 0;
    }
    const auto lengths = cp::palindrome_lengths(text);
    for (std::size_t i = 0; i < lengths.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << lengths[i];
    }
    std::cout << '\n';
}
