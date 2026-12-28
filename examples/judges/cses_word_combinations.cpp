// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "strings/aho_corasick.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    std::size_t count;
    if (!(std::cin >> text >> count)) return 0;
    cp::AhoCorasick dictionary;
    std::vector<std::pair<cp::AhoCorasick::State, std::size_t>> terminals;
    for (std::size_t i = 0; i < count; ++i) {
        std::string word;
        std::cin >> word;
        if (word.size() <= text.size()) terminals.emplace_back(dictionary.add(word), word.size());
    }
    dictionary.build();
    std::vector<std::size_t> length(dictionary.size());
    for (const auto& [state, size] : terminals) length[state] = size;

    constexpr int mod = 1'000'000'007;
    std::vector<int> ways(text.size() + 1);
    ways[0] = 1;
    cp::AhoCorasick::State active = 0;
    for (std::size_t end = 1; end <= text.size(); ++end) {
        active = dictionary.advance(active, text[end - 1]);
        for (auto state = active; state != 0; state = dictionary.failure(state)) {
            if (length[state] == 0) continue;
            ways[end] += ways[end - length[state]];
            if (ways[end] >= mod) ways[end] -= mod;
        }
    }
    std::cout << ways.back() << '\n';
}
