// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>

#include "strings/minimum_rotation.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string text;
    if (std::cin >> text) {
        const auto first = cp::minimum_rotation(text);
        std::cout << text.substr(first) << text.substr(0, first) << '\n';
    }
}
