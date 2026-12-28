// SPDX-License-Identifier: MIT
#include <cstdint>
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

    const auto lcp = cp::suffix_index(text).second;
    const std::uint64_t length = text.size();
    std::uint64_t distinct = length * (length + 1) / 2;
    for (const auto common : lcp) {
        distinct -= common;
    }
    std::cout << distinct << '\n';
}
