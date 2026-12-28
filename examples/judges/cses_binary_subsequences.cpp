// SPDX-License-Identifier: MIT
#include <iostream>

#include "strings/subsequence_construction.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    unsigned n;
    std::cin >> n;
    std::cout << cp::shortest_binary_subsequence_count_word(n) << '\n';
}
