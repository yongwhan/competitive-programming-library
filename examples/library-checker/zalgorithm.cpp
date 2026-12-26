// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>

#include "strings/pattern_matching.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!(std::cin >> text)) {
        return 0;
    }
    const auto z = cp::z_function(text);
    std::cout << text.size();
    for (std::size_t i = 1; i < z.size(); ++i) {
        std::cout << ' ' << z[i];
    }
    std::cout << '\n';
}
