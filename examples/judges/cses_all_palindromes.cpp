// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>

#include "strings/palindromic_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!(std::cin >> text)) return 0;
    cp::PalindromicTree suffixes;
    for (std::size_t i = 0; i < text.size(); ++i) {
        suffixes.append(text[i]);
        std::cout << suffixes.longest_suffix_length() << (i + 1 == text.size() ? '\n' : ' ');
    }
}
