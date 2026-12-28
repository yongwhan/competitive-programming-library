// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "sorting-searching/permutation_sort_witnesses.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    std::cin >> n;
    std::vector<std::size_t> values(n);
    for (auto& value : values) {
        std::cin >> value;
        --value;
    }
    const auto operations = cp::permutation_sort_reversals(values);
    std::cout << operations.size() << '\n';
    for (const auto& [a, b] : operations) std::cout << a + 1 << ' ' << b << '\n';
}
