// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>

#include "strings/distinct_subsequences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!(std::cin >> text)) return 0;
    std::cout << cp::count_distinct_nonempty_subsequences(text, 1'000'000'007) << '\n';
}
