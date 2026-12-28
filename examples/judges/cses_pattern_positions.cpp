// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>

#include "strings/suffix_automaton.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    std::size_t count;
    if (!(std::cin >> text >> count)) return 0;
    const cp::SuffixAutomaton index(text);
    std::string pattern;
    while (count--) {
        std::cin >> pattern;
        const auto position = index.first_occurrence(pattern);
        if (position) {
            std::cout << *position + 1 << '\n';
        } else {
            std::cout << "-1\n";
        }
    }
}
