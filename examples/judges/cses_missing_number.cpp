// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <vector>

#include "introductory/integer_sequences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::uint64_t> values(n - 1);
    for (auto& value : values) std::cin >> value;
    std::cout << cp::missing_positive_integer(n, values) << '\n';
}
