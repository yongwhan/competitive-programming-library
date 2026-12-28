// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "strings/pattern_matching.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!(std::cin >> text)) return 0;
    const auto prefix = cp::prefix_function(text);
    std::vector<std::size_t> borders;
    for (auto size = prefix.back(); size != 0; size = prefix[size - 1]) {
        borders.push_back(size);
    }
    for (auto i = borders.size(); i-- > 0;) {
        if (i + 1 != borders.size()) std::cout << ' ';
        std::cout << borders[i];
    }
    std::cout << '\n';
}
