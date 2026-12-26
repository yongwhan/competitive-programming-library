// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "strings/aho_corasick.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count;
    if (!(std::cin >> count)) {
        return 0;
    }
    cp::AhoCorasick automaton;
    std::vector<cp::AhoCorasick::State> terminal;
    terminal.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        std::string pattern;
        std::cin >> pattern;
        terminal.push_back(automaton.add(pattern));
    }
    automaton.build();

    std::cout << automaton.size() << '\n';
    const auto states = static_cast<cp::AhoCorasick::State>(automaton.size());
    for (cp::AhoCorasick::State state = 1; state < states; ++state) {
        std::cout << automaton.parent(state) << ' ' << automaton.failure(state) << '\n';
    }
    for (std::size_t i = 0; i < count; ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << terminal[i];
    }
    std::cout << '\n';
}
