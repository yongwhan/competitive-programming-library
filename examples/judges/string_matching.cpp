// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>

#include "strings/pattern_occurrences.hpp"
#include "strings/pattern_matching.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text, pattern;
    if (std::cin >> text >> pattern) {
        std::cout << cp::kmp_matches(text, pattern).size() << '\n';
    }
}
