// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>

#include "strings/string_reordering.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!(std::cin >> text)) return 0;
    const auto result = cp::uppercase_adjacent_distinct_reorder(text);
    if (result) std::cout << *result << '\n';
    else std::cout << "-1\n";
}
