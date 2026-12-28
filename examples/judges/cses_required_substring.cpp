// SPDX-License-Identifier: MIT
#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "strings/pattern_matching.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t size;
    std::string pattern;
    if (!(std::cin >> size >> pattern)) return 0;
    const auto m = pattern.size();
    const auto prefix = cp::prefix_function(pattern);
    std::vector<std::array<std::size_t, 26>> transition(m + 1);
    for (std::size_t matched = 0; matched < m; ++matched) {
        for (std::size_t symbol = 0; symbol < 26; ++symbol) {
            if (pattern[matched] == static_cast<char>('A' + symbol)) {
                transition[matched][symbol] = matched + 1;
            } else if (matched != 0) {
                transition[matched][symbol] = transition[prefix[matched - 1]][symbol];
            }
        }
    }
    transition[m].fill(m);

    constexpr int mod = 1'000'000'007;
    std::vector<int> ways(m + 1), next(m + 1);
    ways[0] = 1;
    for (std::size_t i = 0; i < size; ++i) {
        std::fill(next.begin(), next.end(), 0);
        for (std::size_t matched = 0; matched <= m; ++matched) {
            for (const auto to : transition[matched]) {
                next[to] += ways[matched];
                if (next[to] >= mod) next[to] -= mod;
            }
        }
        ways.swap(next);
    }
    std::cout << ways[m] << '\n';
}
