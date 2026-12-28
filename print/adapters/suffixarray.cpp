// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>

#include "strings/suffix_index.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!(std::cin >> text)) {
        return 0;
    }
    const auto order = cp::suffix_index(text).first;
    for (std::size_t i = 0; i < order.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << order[i];
    }
    std::cout << '\n';
}
