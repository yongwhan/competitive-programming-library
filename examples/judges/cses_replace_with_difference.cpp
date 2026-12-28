// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "dynamic-programming/bounded_selection.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    std::cin >> n;
    std::vector<int> values(n);
    for (auto& value : values) std::cin >> value;
    const auto operations = cp::zero_difference_operations(values);
    if (!operations) {
        std::cout << "-1\n";
        return 0;
    }
    for (const auto& [a, b] : *operations) std::cout << a << ' ' << b << '\n';
}
