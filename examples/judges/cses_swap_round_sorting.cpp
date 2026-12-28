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
    const auto rounds = cp::permutation_swap_rounds(values);
    std::cout << rounds.size() << '\n';
    for (const auto& round : rounds) {
        std::cout << round.size() << '\n';
        for (const auto& [a, b] : round) std::cout << a + 1 << ' ' << b + 1 << '\n';
    }
}
