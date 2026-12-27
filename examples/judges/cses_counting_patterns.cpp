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
    if (!(std::cin >> text >> count)) {
        return 0;
    }
    const cp::SuffixAutomaton index(text);
    std::string pattern;
    for (std::size_t i = 0; i < count; ++i) {
        std::cin >> pattern;
        std::cout << index.count_occurrences(pattern) << '\n';
    }
}
