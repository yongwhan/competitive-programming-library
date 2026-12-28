// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <string>

#include "introductory/constructive_sequences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    const auto count = std::uint64_t{1} << n;
    std::string row(n, '0');
    for (std::uint64_t i = 0; i < count; ++i) {
        const auto gray = cp::reflected_gray_code(i);
        for (int bit = 0; bit < n; ++bit) row[n - bit - 1] = (gray >> bit) & 1 ? '1' : '0';
        std::cout << row << '\n';
    }
}
