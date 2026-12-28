// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "strings/pattern_matching.hpp"
#include "strings/z_function.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!(std::cin >> text)) return 0;
    const auto print = [](const std::vector<std::size_t>& values) {
        for (std::size_t i = 0; i < values.size(); ++i) {
            std::cout << values[i] << (i + 1 == values.size() ? '\n' : ' ');
        }
    };
    print(cp::z_function(text));
    print(cp::prefix_function(text));
}
