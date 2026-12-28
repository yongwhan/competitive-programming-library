// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>

#include "strings/balanced_substrings.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    std::cin >> text;
    std::cout << cp::balanced_alphabet_substring_count(text) << '\n';
}
