// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>

#include "dynamic-programming/longest_common_subsequence.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t queries;
    if (!(std::cin >> queries)) {
        return 0;
    }
    for (std::size_t i = 0; i < queries; ++i) {
        std::string first, second;
        std::cin >> first >> second;
        std::cout << cp::lcs_length(first, second) << '\n';
    }
}
