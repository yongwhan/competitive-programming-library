// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <string>

#include "strings/suffix_automaton.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    std::uint64_t rank;
    if (!(std::cin >> text >> rank)) return 0;
    const cp::SuffixAutomaton index(text);
    std::cout << *index.kth_substring_with_multiplicity(rank) << '\n';
}
