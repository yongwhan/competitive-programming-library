// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>

#include "strings/palindromic_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string text;
    if (!(std::cin >> text)) {
        return 0;
    }
    cp::PalindromicTree tree;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << tree.append(text[i]);
    }
    std::cout << '\n';
}
