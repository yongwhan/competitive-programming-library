// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>

#include "strings/z_function.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!(std::cin >> text)) return 0;
    const auto z = cp::z_function(text);
    for (std::size_t shift = 1; shift < text.size(); ++shift) {
        if (z[shift] == text.size() - shift) std::cout << shift << ' ';
    }
    std::cout << text.size() << '\n';
}
