// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "strings/pattern_matching.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string word;
    if (!(std::cin >> word)) return 0;
    const auto prefix = cp::prefix_function(word);
    std::vector<std::size_t> occurrences(word.size() + 1, 1);
    // Each prefix occurs ending at itself. Pass those totals to shorter borders.
    for (std::size_t length = word.size(); length > 0; --length) {
        occurrences[prefix[length - 1]] += occurrences[length];
    }

    std::vector<std::size_t> borders;
    for (std::size_t length = word.size(); length > 0; length = prefix[length - 1]) {
        borders.push_back(length);
    }
    std::cout << borders.size() << '\n';
    for (auto border = borders.rbegin(); border != borders.rend(); ++border) {
        std::cout << *border << ' ' << occurrences[*border] << '\n';
    }
}
