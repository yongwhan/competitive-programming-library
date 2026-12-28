// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>

#include "strings/suffix_automaton.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!(std::cin >> text)) return 0;
    std::cout << cp::SuffixAutomaton(text).distinct_substrings() << '\n';
}
