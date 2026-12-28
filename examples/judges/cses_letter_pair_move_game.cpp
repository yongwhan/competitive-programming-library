// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>

#include "graphs/state_puzzles.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    std::string state;
    std::cin >> n >> state;
    const auto answer = cp::sort_letter_pairs(std::move(state));
    if (!answer) {
        std::cout << "-1\n";
        return 0;
    }
    std::cout << answer->size() << '\n';
    for (const auto& move : *answer) std::cout << move << '\n';
}
